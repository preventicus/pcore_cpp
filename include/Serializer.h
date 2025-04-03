/*

Created by Steve Merschel 2023

Copyright © 2023 PREVENTICUS GmbH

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

#ifndef PCORE_CPP_SERIALIZER_H
#define PCORE_CPP_SERIALIZER_H

#include "interfaces/Serializable.h"

#include "models/Data.h"
#include "models/SectionIdxs.h"
#include "models/UncompressedValues.h"

namespace PCore {
  class Serializer final : public Serializable {
   public:
    /**
     * @brief Serializes the data from given Sensors into a specific data format, considering the timezone offset.
     *
     * This function serializes the data from the provided Sensors into a specific data format, taking into account
     * the given timezone offset in minutes. The serialized data can be obtained by passing the desired data format.
     *
     * @param sensors The Sensors object which contains the data to be serialized.
     * @param timezoneOffsetInMin The timezone offset in minutes to be considered during serialization.
     * @param dataForm The data format to be used for serialization.
     * @return The serialized data in the specified data format.
     */
    [[nodiscard]] DataPb serialize(Sensors sensors, TimezoneOffset timezoneOffsetInMin, DataForm dataForm) const final;

   private:
    /**
     * @brief Serialize to the headerPb pointer with given timezone offset.
     *
     * This function serializes the object into headerPb.
     *
     * @param headerPb The pointer to be serialised in.
     * @param timezoneOffsetInMin The timezone offset in minutes.
     */
    static void serialize(HeaderPb* headerPb, TimezoneOffset timezoneOffsetInMin);

    /**
     * @brief Serialize to the versionPb pointer.
     *
     * This function serializes the object into versionPb.
     * The Version is set automatically.
     *
     * @param versionPb The pointer to be serialised in.
     */
    static void serialize(VersionPb* versionPb);

    /**
     * @brief Serialize to the bodyPb pointer.
     *
     * This function serializes the given Sensors into bodyPb in the given dataForm.
     *
     * @param bodyPb The pointer to be serialised in.
     * @param sensors The list of Sensors to be serialized.
     * @param dataForm The desired data form.
     */
    static void serialize(BodyPb* bodyPb, const Sensors& sensors, DataForm dataForm);

    /**
     * @brief Serialize to the sensorPb pointer.
     *
     * This function serializes the given sensor into sensorPb in the given dataForm.
     *
     * @param sensorPb The pointer to be serialised in.
     * @param sensor The sensor to be serialized.
     * @param dataForm The desired data form.
     */
    static void serialize(SensorPb* sensorPb, const Sensor& sensor, DataForm dataForm);

    /**
     * @brief Serialize to the compressedTimestampsContainerPb pointer.
     *
     * This function serializes the given compressedTimestamps into compressedTimestampsContainerPb.
     *
     * @param compressedTimestampsContainerPb The pointer to be serialised in.
     * @param compressedTimestamps The compressedTimestamps to be serialized.
     */
    static void serialize(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const CompressedTimestamps& compressedTimestamps);

    /**
     * @brief Serialize to the uncompressedTimestampsContainerPb pointer.
     *
     * This function serializes the given compressedTimestamps into uncompressedTimestampsContainerPb.
     *
     * @param uncompressedTimestampsContainerPb The pointer to be serialised in.
     * @param compressedTimestamps The compressedTimestamps to be serialized.
     */
    static void serialize(UncompressedTimestampsContainerPb* uncompressedTimestampsContainerPb, const CompressedTimestamps& compressedTimestamps);

    /**
     * @brief Serialize to the uncompressedTimestampsContainerPb pointer.
     *
     * This function serializes the given UnixTimestamps into uncompressedTimestampsContainerPb.
     *
     * @param uncompressedTimestampsContainerPb The pointer to be serialised in.
     * @param unixTimestamps The UnixTimestamps to be serialized.
     */
    static void serialize(UncompressedTimestampsContainerPb* uncompressedTimestampsContainerPb, const UnixTimestamps& unixTimestamps);

    /**
     * @brief Serialize to the compressedTimestampsContainerPb pointer.
     *
     * This function serializes the given UnixTimestamps into compressedTimestampsContainerPb.
     *
     * @param compressedTimestampsContainerPb The pointer to be serialised in.
     * @param unixTimestamps The UnixTimestamps to be serialized.
     */
    static void serialize(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const UnixTimestamps& unixTimestamps);

    /**
     * @brief Serialize to the photoplethysmographContainerPb pointer.
     *
     * This function serializes the given Photoplethysmographs into photoplethysmographContainerPb in the given data form .
     *
     * @param photoplethysmographContainerPb The pointer to be serialised in.
     * @param photoplethysmographs The Photoplethysmographs to be serialized.
     * @param dataForm The desired data form.
     */
    static void serialize(PhotoplethysmographContainerPb* photoplethysmographContainerPb, const Photoplethysmographs& photoplethysmographs, DataForm dataForm);

    /**
     * @brief Serialize to the accelerometerContainerPb pointer.
     *
     * This function serializes the given Accelerometers into accelerometerContainerPb in the given data form .
     *
     * @param accelerometerContainerPb The pointer to be serialised in.
     * @param accelerometers The Accelerometers to be serialized.
     * @param dataForm The desired data form.
     */
    static void serialize(AccelerometerContainerPb* accelerometerContainerPb, const Accelerometers& accelerometers, DataForm dataForm);

    /**
     * @brief Serialize to the photoplethysmographPb pointer.
     *
     * This function serializes the given photoplethysmograph into photoplethysmographPb in the given data form .
     *
     * @param photoplethysmographPb The pointer to be serialised in.
     * @param photoplethysmograph The photoplethysmograph to be serialized.
     * @param dataForm The desired data form.
     */
    static void serialize(PhotoplethysmographPb* photoplethysmographPb, const Photoplethysmograph& photoplethysmograph, DataForm dataForm);

    /**
     * @brief Serialize to the accelerometerPb pointer.
     *
     * This function serializes the given Accelerometers into accelerometerPb in the given data form .
     *
     * @param accelerometerPb The pointer to be serialised in.
     * @param accelerometers The Accelerometers to be serialized.
     * @param dataForm The desired data form.
     */
    static void serialize(AccelerometerPb* accelerometerPb, const Accelerometer& accelerometer, DataForm dataForm);

    /**
     * @brief Serialize to the uncompressedValuesContainerPb pointer.
     *
     * This function serializes the given UncompressedValues into uncompressedValuesContainerPb.
     *
     * @param uncompressedValuesContainerPb The pointer to be serialised in.
     * @param uncompressedValues The UncompressedValues to be serialized.
     */
    static void serialize(UncompressedValuesContainerPb* uncompressedValuesContainerPb, const UncompressedValues& uncompressedValues);

    /**
     * @brief Serialize to the compressedValuesContainerPb pointer.
     *
     * This function serializes the given CompressedValues into compressedValuesContainerPb.
     *
     * @param compressedValuesContainerPb The pointer to be serialised in.
     * @param compressedValues The CompressedValues to be serialized.
     */
    static void serialize(CompressedValuesContainerPb* compressedValuesContainerPb, const CompressedValues& compressedValues);

    /**
     * @brief Serialize to the compressedValuesContainerPb pointer.
     *
     * This function serializes the given UncompressedValues into compressedValuesContainerPb.
     *
     * @param compressedValuesContainerPb The pointer to be serialised in.
     * @param uncompressedValues The UncompressedValues to be serialized.
     */
    static void serializeToCompressedValues(CompressedValuesContainerPb* compressedValuesContainerPb, const UncompressedValues& uncompressedValues);

    /**
     * @brief Serialize to the uncompressedValuesContainerPb pointer.
     *
     * This function serializes the given CompressedValues into uncompressedValuesContainerPb.
     *
     * @param uncompressedValuesContainerPb The pointer to be serialised in.
     * @param compressedValues The CompressedValues to be serialized.
     */
    static void serializeToUncompressedValues(UncompressedValuesContainerPb* uncompressedValuesContainerPb, const CompressedValues& compressedValues);

    /**
     * @brief Finds the section indexes in the given unixTimestampsInMs object.
     *
     * This function finds the section indexes in the given unixTimestampsInMs object and returns them as a SectionIdxs object.
     *
     * @param unixTimestampsInMs The unixTimestampsInMs object to find section indexes for.
     * @return A SectionIdxs object containing the section indexes.
     */
    [[nodiscard]] static SectionIdxs findSectionIdxs(const UnixTimestamps& unixTimestampsInMs) noexcept;
  };
}  // namespace PCore
#endif  // PCORE_CPP_SERIALIZER_H
