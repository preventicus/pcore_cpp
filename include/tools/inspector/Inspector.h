/*

Created by Steve Merschel 2026

Copyright © 2026 PREVENTICUS GmbH

Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice,
   this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its contributors
   may be used to endorse or promote products derived from this software without
   specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*/

#ifndef PCORE_CPP_INSPECTOR_H
#define PCORE_CPP_INSPECTOR_H

#include <cstddef>
#include <optional>
#include <string>
#include <vector>
#include "ProtobufDefinitions.h"
#include "models/Data.h"
#include "models/Metadata.h"
#include "models/Sensor.h"
#include "models/UnixTimestamp.h"
#include "models/Version.h"

namespace PCore {
  /**
   * @class Inspector
   * @brief Inspects compressed data without decompressing it, and validates data.
   *
   * The validation implements the numbered validation rules of the pcore specification ("Validation" → "Compression" and
   * "Decompression") in the listed order. DataCompressor, DataDecompressor, PcoreFile and Converter call it, so that only
   * valid data is compressed, decompressed, written or read.
   *
   * The get... functions expect valid compressed data and do not validate it themselves, so that they stay cheap.
   * Data returned by PcoreFile::readPcoreBinary (unless its validation was switched off), Converter::convertFromJson and
   * DataCompressor::compress is valid. A DataPb from any other source has to be checked with validateCompressed first;
   * for invalid data the results of the get... functions are meaningless, but they never read outside of the data and never throw.
   */
  class Inspector {
   public:
    /**
     * @brief Returns the first Unix timestamp of compressed data.
     * @param dataPb Valid compressed data.
     * @return The first Unix timestamp in milliseconds, 0 if there is no timestamps container.
     */
    [[nodiscard]] static UnixTimestamp getFirstUnixTimestamp(const DataPb& dataPb) noexcept;

    /**
     * @brief Returns the last Unix timestamp of compressed data.
     * @param dataPb Valid compressed data.
     * @return The last Unix timestamp in milliseconds, 0 if there is no timestamps container,
     *         or the first Unix timestamp if the container holds no sections or its three vectors differ in length
     *         (invalid data, which is not rejected here).
     */
    [[nodiscard]] static UnixTimestamp getLastUnixTimestamp(const DataPb& dataPb) noexcept;

    /**
     * @brief Returns the number of sections of the compressed timestamps.
     * @param dataPb Compressed data.
     * @return The number of sections, 0 if there is no timestamps container.
     */
    [[nodiscard]] static size_t getNumberOfSections(const DataPb& dataPb) noexcept;

    /**
     * @brief Returns the number of values (elements) per sensor, taken from the first sensor.
     * @param dataPb Valid compressed data.
     * @return The number of values, 0 if there is no sensor.
     */
    [[nodiscard]] static size_t getNumberOfElements(const DataPb& dataPb) noexcept;

    /**
     * @brief Returns the sensor types of all sensors in their order.
     * @param dataPb Compressed data.
     * @return The sensor types; std::nullopt for a sensor without sensor type.
     */
    [[nodiscard]] static std::vector<SensorType> getSensorTypes(const DataPb& dataPb);

    /**
     * @brief Validates decompressed data before it is compressed (the version rule and compression rules 1 to 12 of the pcore
     *        specification).
     *
     * The version rule is checked first: the pcore version of the metadata must be supported (see isUnsupportedVersion); the
     * minimum reader version is not considered. So data of a newer version that could be decompressed is not compressed again.
     *
     * In addition (C++-specific), the strings of the device must be valid UTF-8, see checkDeviceStrings, and the data must
     * hold at most 2^31 - 1 Unix timestamps, the number of elements that a repeated field of protobuf can hold.
     *
     * @param data The decompressed data.
     * @throws InvalidDataException If the data is structurally inconsistent.
     * @throws WrongValueException If a single value is outside of its allowed range.
     * @throws UnsupportedVersionException If the pcore version of the data is not supported.
     */
    static void validateDecompressed(const Data& data);

    /**
     * @brief Validates compressed data before it is decompressed (the version rule and decompression rules 1 to 12 of the pcore
     *        specification).
     *
     * The version rule is checked first: the minimum reader version of the metadata, or its pcore version if it has none (data
     * written before version 2.2.0), must be supported (see isUnsupportedVersion).
     * Sensor types and the uniqueness of sensor identifications are intentionally not checked, so that files written before
     * the channel fields existed can be read. In addition (C++-specific), every decompressed Unix timestamp must fit into the
     * signed 64-bit UnixTimestamp, and the strings of the device must be valid UTF-8 (see checkDeviceStrings).
     *
     * @param dataPb The compressed data.
     * @throws InvalidDataException If the compressed data is structurally inconsistent.
     * @throws WrongValueException If a single value is outside of its allowed range.
     * @throws UnsupportedVersionException If the minimum reader version of the data (or its pcore version) is not supported.
     */
    static void validateCompressed(const DataPb& dataPb);

   private:
    /**
     * @brief Returns whether data of a version must be rejected (IsUnsupportedVersion of the version rule of the pcore specification).
     *
     * A version is supported if it has the same major number and not a higher minor number than the implemented version; the
     * patch number is not compared. A version that is not set or is 0.0.0 counts as 2.0.0, since files of version 2.0.0 exist
     * that do not carry their version.
     *
     * @param dataVersion The version from the metadata of the data, std::nullopt if it is not set.
     * @param implementedVersion The version of the specification that this library implements (PcoreVersion).
     * @return true if the data must be rejected.
     */
    [[nodiscard]] static bool isUnsupportedVersion(std::optional<Version> dataVersion, const Version& implementedVersion) noexcept;

    /**
     * @brief Checks that every double value is finite (compression rule 7, decompression rule 9).
     * @tparam DoubleRange A range of doubles: DoubleValues or the values of a DoubleValuesContainerPb.
     * @param values The double values.
     * @throws WrongValueException If a value is NaN or infinite.
     */
    template <typename DoubleRange>
    static void checkDoubleValuesFinite(const DoubleRange& values);

    /**
     * @brief Checks that the timezone offset is between -720 and 840 minutes (compression rule 8, decompression rule 10).
     * @param timezoneOffsetInMin The timezone offset in minutes.
     * @throws WrongValueException If the timezone offset is out of range.
     */
    static void checkTimezoneOffset(TimezoneOffset timezoneOffsetInMin);

    /**
     * @brief Checks that a photoplethysmograph has its light set, as color or as wavelength (rule 11).
     * @param type The sensor type; other sensor types and sensors without sensor type are not checked.
     * @throws InvalidDataException If the light of a photoplethysmograph is not set.
     */
    static void checkPhotoplethysmographLight(const SensorType& type);

    /**
     * @brief Checks the allowed values of a sensor type (rule 12, section "Allowed sensor values" of the pcore specification).
     * @param type The sensor type; sensors without sensor type are not checked.
     * @throws WrongValueException If a value of the sensor type is not allowed.
     */
    static void checkSensorTypeValues(const SensorType& type);

    /**
     * @brief Checks that name, manufacturer and id of a device are valid UTF-8 (C++-specific).
     *
     * They are protobuf strings, which have to be valid UTF-8. Protobuf only logs an error when it writes an invalid one,
     * but rejects it when it reads, so without this check a file could be written that cannot be read again.
     * In C++ a std::string can hold any bytes, e.g. Latin-1 text of a device; in pcore_ts every string is valid UTF-8.
     *
     * @param name The name of the device.
     * @param manufacturer The manufacturer of the device.
     * @param id The id of the device.
     * @throws WrongValueException If one of the strings is not valid UTF-8.
     */
    static void checkDeviceStrings(const std::string& name, const std::string& manufacturer, const std::string& id);
  };
}  // namespace PCore

#endif  // PCORE_CPP_INSPECTOR_H
