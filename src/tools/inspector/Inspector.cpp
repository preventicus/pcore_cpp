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

#include "tools/inspector/Inspector.h"
#include <cmath>
#include <limits>
#include <set>
#include <string>
#include "Exceptions.h"
#include "PcoreVersion.h"
#include "compressor/TimestampsCompressor.h"
#include "decompressor/SensorDecompressor.h"
#include "decompressor/TimestampsDecompressor.h"

using namespace PCore;

namespace {
  constexpr int64_t UINT32_MAX_VALUE = std::numeric_limits<uint32_t>::max();
  constexpr int64_t INT64_MAX_VALUE = std::numeric_limits<int64_t>::max();
  constexpr TimezoneOffset MIN_TIMEZONE_OFFSET_IN_MIN = -720;
  constexpr TimezoneOffset MAX_TIMEZONE_OFFSET_IN_MIN = 840;
  constexpr Wavelength MIN_PHOTOPLETHYSMOGRAPH_WAVELENGTH_NM = 350;
  constexpr Wavelength MAX_PHOTOPLETHYSMOGRAPH_WAVELENGTH_NM = 1000;
  constexpr Channel MAX_ELECTROCARDIOGRAM_CHANNEL = 22;
  // protobuf counts the elements of a repeated field with an int
  constexpr size_t MAX_NUMBER_OF_UNIX_TIMESTAMPS = std::numeric_limits<int32_t>::max();

  size_t numberOfValues(const SensorPb& sensorPb) noexcept {
    if (sensorPb.has_int_values_container()) {
      return sensorPb.int_values_container().values_size();
    }
    if (sensorPb.has_double_values_container()) {
      return sensorPb.double_values_container().values_size();
    }
    return 0;
  }

  /*
   * Returns a key that identifies a sensor by its type message including all of its fields,
   * as defined in the section "Sensor identification" of the pcore specification.
   */
  std::string getSensorIdentification(const SensorType& type) {
    if (holds<Photoplethysmograph>(type)) {
      const auto& photoplethysmograph = std::get<Photoplethysmograph>(*type);
      std::string light = "none";
      if (photoplethysmograph.lightHolds<Color>()) {
        light = "color=" + std::to_string(std::get<Color>(*photoplethysmograph.light));
      }
      if (photoplethysmograph.lightHolds<Wavelength>()) {
        light = "wavelengthNm=" + std::to_string(std::get<Wavelength>(*photoplethysmograph.light));
      }
      return "photoplethysmograph(" + light + ", channel=" + std::to_string(photoplethysmograph.channel) + ")";
    }
    if (holds<Accelerometer>(type)) {
      const auto& accelerometer = std::get<Accelerometer>(*type);
      return "accelerometer(type=" + std::to_string(accelerometer.type) + ", channel=" + std::to_string(accelerometer.channel) + ")";
    }
    if (holds<Electrocardiogram>(type)) {
      return "electrocardiogram(channel=" + std::to_string(std::get<Electrocardiogram>(*type).channel) + ")";
    }
    // unreachable, since rule 9 rejects sensors without sensor type before
    return "none";
  }

  /*
   * Returns whether text is valid UTF-8 as defined in RFC 3629: no overlong encodings, no surrogates (U+D800 to U+DFFF),
   * nothing beyond U+10FFFF. This is what protobuf requires of a string field.
   */
  bool isValidUtf8(const std::string& text) noexcept {
    const auto* bytes = reinterpret_cast<const unsigned char*>(text.data());
    const size_t size = text.size();
    size_t i = 0;
    while (i < size) {
      const unsigned char first = bytes[i];
      if (first < 0x80) {
        i++;
        continue;
      }
      // the number of continuation bytes and the allowed range of the second byte, which excludes overlong encodings,
      // surrogates and code points beyond U+10FFFF
      size_t numberOfContinuationBytes = 0;
      unsigned char secondMin = 0x80;
      unsigned char secondMax = 0xBF;
      if (first >= 0xC2 && first <= 0xDF) {
        numberOfContinuationBytes = 1;
      } else if (first == 0xE0) {
        numberOfContinuationBytes = 2;
        secondMin = 0xA0;
      } else if (first == 0xED) {
        numberOfContinuationBytes = 2;
        secondMax = 0x9F;
      } else if (first >= 0xE1 && first <= 0xEF) {
        numberOfContinuationBytes = 2;
      } else if (first == 0xF0) {
        numberOfContinuationBytes = 3;
        secondMin = 0x90;
      } else if (first >= 0xF1 && first <= 0xF3) {
        numberOfContinuationBytes = 3;
      } else if (first == 0xF4) {
        numberOfContinuationBytes = 3;
        secondMax = 0x8F;
      } else {
        return false;  // a continuation byte without start byte, or a byte that never occurs in UTF-8 (0xC0, 0xC1, 0xF5 to 0xFF)
      }
      if (size - i <= numberOfContinuationBytes || bytes[i + 1] < secondMin || bytes[i + 1] > secondMax) {
        return false;
      }
      for (size_t k = 2; k <= numberOfContinuationBytes; k++) {
        if (bytes[i + k] < 0x80 || bytes[i + k] > 0xBF) {
          return false;
        }
      }
      i += numberOfContinuationBytes + 1;
    }
    return true;
  }

  /*
   * Returns the last Unix timestamp of a timestamps container whose three vectors have the same length (decompression rule 2);
   * without sections it is the first Unix timestamp. This is the only place that holds the formula: getLastUnixTimestamp
   * and validateCompressed both use it.
   * It is calculated with 128 bit, which cannot overflow: at most 2^31 sections contribute less than 2^64 each.
   */
  unsigned __int128 calculateLastUnixTimestampInMs(const CompressedTimestampsContainerPb& containerPb) noexcept {
    const int numberOfSections = containerPb.sections_sizes_size();
    unsigned __int128 lastUnixTimestampInMs = containerPb.first_unix_timestamp_ms();
    if (numberOfSections == 0) {
      return lastUnixTimestampInMs;
    }
    // the start of the last section: every outer section duration is the distance to the start of the previous section
    for (int i = 1; i < numberOfSections; i++) {
      lastUnixTimestampInMs += containerPb.outer_sections_durations_ms(i);
    }
    // Sections sizes are at least 1 in valid data. Calculated unsigned, so that a size of 0 wraps around instead of being undefined.
    const uint32_t numberOfStepsInLastSection = containerPb.sections_sizes(numberOfSections - 1) - 1;
    lastUnixTimestampInMs += static_cast<unsigned __int128>(containerPb.inner_sections_durations_ms(numberOfSections - 1)) * numberOfStepsInLastSection;
    return lastUnixTimestampInMs;
  }
}  // namespace

template <typename DoubleRange>
void Inspector::checkDoubleValuesFinite(const DoubleRange& values) {
  for (const double value : values) {
    if (!std::isfinite(value)) {
      throw WrongValueException("Inspector::checkDoubleValuesFinite", "Double values must be finite");
    }
  }
}

/*
 * Transliteration of IsUnsupportedVersion of the pcore specification ("Validation" → "Version").
 * The patch number is not compared, since a patch version does not change the format.
 */
bool Inspector::isUnsupportedVersion(std::optional<Version> dataVersion, const Version& implementedVersion) noexcept {
  if (!dataVersion.has_value() || *dataVersion == Version{0, 0, 0}) {
    dataVersion = Version{2, 0, 0};
  }
  if (dataVersion->major != implementedVersion.major) {
    return true;
  }
  return dataVersion->minor > implementedVersion.minor;
}

void Inspector::checkTimezoneOffset(const TimezoneOffset timezoneOffsetInMin) {
  if (timezoneOffsetInMin < MIN_TIMEZONE_OFFSET_IN_MIN || timezoneOffsetInMin > MAX_TIMEZONE_OFFSET_IN_MIN) {
    throw WrongValueException("Inspector::checkTimezoneOffset", "Timezone offset must be between -720 and 840");
  }
}

void Inspector::checkPhotoplethysmographLight(const SensorType& type) {
  if (holds<Photoplethysmograph>(type) && !std::get<Photoplethysmograph>(*type).light.has_value()) {
    throw InvalidDataException("Inspector::checkPhotoplethysmographLight", "Photoplethysmograph light must be color or wavelength");
  }
}

/*
 * Checks the allowed values of a sensor type as defined in the section "Allowed sensor values" of the pcore specification.
 * Sensors without sensor type are not checked.
 */
void Inspector::checkSensorTypeValues(const SensorType& type) {
  if (holds<Photoplethysmograph>(type)) {
    const auto& photoplethysmograph = std::get<Photoplethysmograph>(*type);
    if (photoplethysmograph.lightHolds<Color>()) {
      const auto color = std::get<Color>(*photoplethysmograph.light);
      if (color != PhotoplethysmographPb::COLOR_RED && color != PhotoplethysmographPb::COLOR_GREEN && color != PhotoplethysmographPb::COLOR_BLUE) {
        throw WrongValueException("Inspector::checkSensorTypeValues", "Photoplethysmograph color must be RED, GREEN or BLUE");
      }
    }
    if (photoplethysmograph.lightHolds<Wavelength>()) {
      const auto wavelengthNm = std::get<Wavelength>(*photoplethysmograph.light);
      if (wavelengthNm < MIN_PHOTOPLETHYSMOGRAPH_WAVELENGTH_NM || wavelengthNm > MAX_PHOTOPLETHYSMOGRAPH_WAVELENGTH_NM) {
        throw WrongValueException("Inspector::checkSensorTypeValues", "Photoplethysmograph wavelength must be between 350 and 1000");
      }
    }
  }
  if (holds<Accelerometer>(type) && std::get<Accelerometer>(*type).type == AccelerometerPb::TYPE_UNSPECIFIED) {
    throw WrongValueException("Inspector::checkSensorTypeValues", "Accelerometer type must not be UNSPECIFIED");
  }
  if (holds<Electrocardiogram>(type) && std::get<Electrocardiogram>(*type).channel > MAX_ELECTROCARDIOGRAM_CHANNEL) {
    throw WrongValueException("Inspector::checkSensorTypeValues", "Electrocardiogram channel must be less than or equal to 22");
  }
}

void Inspector::checkDeviceStrings(const std::string& name, const std::string& manufacturer, const std::string& id) {
  // the message does not contain the string, which may be personal data
  if (!isValidUtf8(name)) {
    throw WrongValueException("Inspector::checkDeviceStrings", "Device name must be valid UTF-8");
  }
  if (!isValidUtf8(manufacturer)) {
    throw WrongValueException("Inspector::checkDeviceStrings", "Device manufacturer must be valid UTF-8");
  }
  if (!isValidUtf8(id)) {
    throw WrongValueException("Inspector::checkDeviceStrings", "Device id must be valid UTF-8");
  }
}

UnixTimestamp Inspector::getFirstUnixTimestamp(const DataPb& dataPb) noexcept {
  if (!dataPb.has_compressed_timestamps_container()) {
    return 0;
  }
  return static_cast<UnixTimestamp>(dataPb.compressed_timestamps_container().first_unix_timestamp_ms());
}

UnixTimestamp Inspector::getLastUnixTimestamp(const DataPb& dataPb) noexcept {
  if (!dataPb.has_compressed_timestamps_container()) {
    return 0;
  }
  const auto& containerPb = dataPb.compressed_timestamps_container();
  // The getters do not validate, but they must not read beyond the vectors of data that the validation would reject
  // (e.g. read with PcoreFile::readPcoreBinary and switched off validation). Rule 2 is the only rule the formula relies on.
  const int numberOfSections = containerPb.sections_sizes_size();
  if (containerPb.outer_sections_durations_ms_size() != numberOfSections || containerPb.inner_sections_durations_ms_size() != numberOfSections) {
    return static_cast<UnixTimestamp>(containerPb.first_unix_timestamp_ms());
  }
  // for valid data the result fits into int64 (see validateCompressed); for other data it is truncated to 64 bit
  return static_cast<UnixTimestamp>(static_cast<uint64_t>(calculateLastUnixTimestampInMs(containerPb)));
}

size_t Inspector::getNumberOfSections(const DataPb& dataPb) noexcept {
  if (!dataPb.has_compressed_timestamps_container()) {
    return 0;
  }
  return dataPb.compressed_timestamps_container().sections_sizes_size();
}

size_t Inspector::getNumberOfElements(const DataPb& dataPb) noexcept {
  if (dataPb.sensors().empty()) {
    return 0;
  }
  return numberOfValues(dataPb.sensors(0));
}

std::vector<SensorType> Inspector::getSensorTypes(const DataPb& dataPb) {
  std::vector<SensorType> sensorTypes;
  sensorTypes.reserve(dataPb.sensors_size());
  for (const auto& sensorPb : dataPb.sensors()) {
    sensorTypes.push_back(SensorDecompressor::decompressType(sensorPb));
  }
  return sensorTypes;
}

void Inspector::validateDecompressed(const Data& data) {
  // Version rule, checked before all other rules: the pcore version of the data is supported; its minimum reader version is
  // not considered when compressing
  const auto pcoreVersion = data.metadata.has_value() ? data.metadata->pcoreVersion : std::nullopt;
  if (isUnsupportedVersion(pcoreVersion, PcoreVersion::asVersion())) {
    throw UnsupportedVersionException("Inspector::validateDecompressed", "Data must have a pcore version with the major version and at most the minor version of the implemented pcore specification");
  }

  const auto& unixTimestamps = data.timestamps;
  const auto numberOfUnixTimestamps = unixTimestamps.size();

  // Rule 1: at least one Unix timestamp and at least one sensor
  if (numberOfUnixTimestamps == 0 || data.sensors.empty()) {
    throw InvalidDataException("Inspector::validateDecompressed", "Data must hold at least one Unix timestamp and at least one sensor");
  }

  // C++-specific: protobuf cannot hold more values in a repeated field. Every sensor holds as many values (rule 2), and no
  // section can be larger than uint32, so this also is the limit for the values and the sections sizes.
  if (numberOfUnixTimestamps > MAX_NUMBER_OF_UNIX_TIMESTAMPS) {
    throw InvalidDataException("Inspector::validateDecompressed", "Data must hold at most 2^31 - 1 Unix timestamps, the limit of protobuf");
  }

  // Rule 2: every sensor has as many values as there are Unix timestamps
  for (const auto& sensor : data.sensors) {
    if (sensor.numberOfValues() != numberOfUnixTimestamps) {
      throw InvalidDataException("Inspector::validateDecompressed", "Every sensor must hold as many values as there are Unix timestamps");
    }
  }

  // Rule 3: Unix timestamps are strictly increasing
  for (size_t i = 1; i < numberOfUnixTimestamps; i++) {
    if (!(unixTimestamps[i] > unixTimestamps[i - 1])) {
      throw InvalidDataException("Inspector::validateDecompressed", "Unix timestamps must be strictly increasing");
    }
  }

  // Rule 4: no Unix timestamp is negative. The timestamps are strictly increasing, so checking the first one is sufficient.
  if (unixTimestamps[0] < 0) {
    throw WrongValueException("Inspector::validateDecompressed", "Unix timestamps must not be negative");
  }

  // Rule 5: every resulting inner and outer section duration fits into uint32.
  // The sections are taken from the compressor, so that the formula of the specification exists only once; they are only
  // visited and not stored. The durations cannot overflow int64, since the timestamps are strictly increasing and not
  // negative (rules 3 and 4).
  TimestampsCompressor::forEachSection(unixTimestamps, [](uint64_t, const int64_t outerSectionDurationInMs, const int64_t innerSectionDurationInMs) {
    if (outerSectionDurationInMs > UINT32_MAX_VALUE || innerSectionDurationInMs > UINT32_MAX_VALUE) {
      throw WrongValueException("Inspector::validateDecompressed", "Section durations must fit into uint32");
    }
  });

  // Rule 6: every difference between consecutive integer values (and the first value itself) fits into int64
  for (const auto& sensor : data.sensors) {
    if (sensor.valuesHolds<IntValues>()) {
      const auto& values = std::get<IntValues>(*sensor.values);
      for (size_t i = 1; i < values.size(); i++) {
        int64_t difference;
        if (__builtin_sub_overflow(values[i], values[i - 1], &difference)) {
          throw WrongValueException("Inspector::validateDecompressed", "Differences of integer values must fit into int64");
        }
      }
    }
  }

  // Rule 7: every double value is finite
  for (const auto& sensor : data.sensors) {
    if (sensor.valuesHolds<DoubleValues>()) {
      checkDoubleValuesFinite(std::get<DoubleValues>(*sensor.values));
    }
  }

  // Rule 8: timezone offset is between -720 and 840
  if (data.metadata.has_value()) {
    checkTimezoneOffset(data.metadata->timezoneOffsetInMin);
  }

  // Rule 9: every sensor has a sensor type set
  for (const auto& sensor : data.sensors) {
    if (!sensor.type.has_value()) {
      throw InvalidDataException("Inspector::validateDecompressed", "Every sensor must be a photoplethysmograph, accelerometer or electrocardiogram");
    }
  }

  // Rule 10: no two sensors have the same identification
  std::set<std::string> sensorIdentifications;
  for (const auto& sensor : data.sensors) {
    const auto sensorIdentification = getSensorIdentification(sensor.type);
    if (!sensorIdentifications.insert(sensorIdentification).second) {
      throw InvalidDataException("Inspector::validateDecompressed", "Sensor identification must be unique: " + sensorIdentification);
    }
  }

  // Rule 11: every photoplethysmograph has a light set
  for (const auto& sensor : data.sensors) {
    checkPhotoplethysmographLight(sensor.type);
  }

  // Rule 12: every sensor type has allowed values
  for (const auto& sensor : data.sensors) {
    checkSensorTypeValues(sensor.type);
  }

  // C++-specific: the strings of the device are valid UTF-8, so that the written data can be read again
  if (data.metadata.has_value() && data.metadata->device.has_value()) {
    const auto& device = *data.metadata->device;
    checkDeviceStrings(device.name, device.manufacturer, device.id);
  }
}

void Inspector::validateCompressed(const DataPb& dataPb) {
  // Version rule, checked before all other rules: the minimum reader version of the data is supported. Data written before
  // version 2.2.0 has no min_reader_version; then its pcore_version takes its place.
  const auto& metadataPb = dataPb.metadata();
  std::optional<Version> minReaderVersion;
  if (metadataPb.has_min_reader_version()) {
    minReaderVersion = Version{metadataPb.min_reader_version().major(), metadataPb.min_reader_version().minor(), metadataPb.min_reader_version().patch()};
  } else if (metadataPb.has_pcore_version()) {
    minReaderVersion = Version{metadataPb.pcore_version().major(), metadataPb.pcore_version().minor(), metadataPb.pcore_version().patch()};
  }
  if (isUnsupportedVersion(minReaderVersion, PcoreVersion::asVersion())) {
    throw UnsupportedVersionException("Inspector::validateCompressed",
                                      "Data must have a minimum reader version with the major version and at most the minor version of the implemented pcore specification");
  }

  // Rule 1: compressed timestamps with at least one section and at least one sensor
  if (!dataPb.has_compressed_timestamps_container() || dataPb.compressed_timestamps_container().sections_sizes().empty() || dataPb.sensors().empty()) {
    throw InvalidDataException("Inspector::validateCompressed", "Data must hold compressed timestamps with at least one section and at least one sensor");
  }

  const auto& containerPb = dataPb.compressed_timestamps_container();
  const auto& outerSectionsDurationsInMs = containerPb.outer_sections_durations_ms();
  const auto& innerSectionsDurationsInMs = containerPb.inner_sections_durations_ms();
  const auto& sectionsSizes = containerPb.sections_sizes();
  const int numberOfSections = sectionsSizes.size();

  // Rule 2: the three vectors of the timestamps container have the same length
  if (outerSectionsDurationsInMs.size() != numberOfSections || innerSectionsDurationsInMs.size() != numberOfSections) {
    throw InvalidDataException("Inspector::validateCompressed", "Vectors in compressed_timestamps_container must have the same length");
  }

  // Rule 3: every sensor has as many values as the sum of sections_sizes.
  // The sum is calculated with 64 bit, since in 32 bit manipulated sections sizes could wrap around to a small number.
  const uint64_t numberOfUnixTimestamps = TimestampsDecompressor::numberOfUnixTimestamps(containerPb);
  for (const auto& sensorPb : dataPb.sensors()) {
    if (numberOfValues(sensorPb) != numberOfUnixTimestamps) {
      throw InvalidDataException("Inspector::validateCompressed", "Every sensor must hold as many values as there are Unix timestamps");
    }
  }

  // Rule 4: all sections sizes are greater than 0
  for (const uint32_t sectionSize : sectionsSizes) {
    if (sectionSize == 0) {
      throw InvalidDataException("Inspector::validateCompressed", "Any value in sections_sizes must be greater than 0");
    }
  }

  // Rule 5: the first outer section duration is 0
  if (outerSectionsDurationsInMs[0] != 0) {
    throw InvalidDataException("Inspector::validateCompressed", "First value in outer_sections_durations_ms must always be 0");
  }

  // Rule 6: sections do not overlap, i.e. every other outer section duration is greater than the duration covered by the
  // previous section. The product is calculated with 64 bit, the sections sizes are greater than 0 (rule 4).
  for (int i = 1; i < numberOfSections; i++) {
    const uint64_t previousSectionDurationInMs = (static_cast<uint64_t>(sectionsSizes[i - 1]) - 1) * innerSectionsDurationsInMs[i - 1];
    if (!(outerSectionsDurationsInMs[i] > previousSectionDurationInMs)) {
      throw InvalidDataException("Inspector::validateCompressed", "Sections in compressed_timestamps_container must not overlap");
    }
  }

  // Rule 7: an inner section duration is 0 if and only if its section consists of a single timestamp
  for (int i = 0; i < numberOfSections; i++) {
    if ((innerSectionsDurationsInMs[i] == 0) != (sectionsSizes[i] == 1)) {
      throw InvalidDataException("Inspector::validateCompressed", "inner_sections_durations_ms must be 0 exactly for sections with a single timestamp");
    }
  }

  // C++-specific: every decompressed Unix timestamp fits into the signed 64-bit UnixTimestamp.
  // The timestamps are strictly increasing (rules 5 to 7), so checking the last one is sufficient. It is calculated with
  // 128 bit by calculateLastUnixTimestampInMs.
  if (calculateLastUnixTimestampInMs(containerPb) > static_cast<unsigned __int128>(INT64_MAX_VALUE)) {
    throw WrongValueException("Inspector::validateCompressed", "Decompressed Unix timestamps must fit into int64");
  }

  // Rule 8: every decompressed integer value fits into int64
  for (const auto& sensorPb : dataPb.sensors()) {
    if (sensorPb.has_int_values_container()) {
      int64_t value = 0;
      for (const int64_t difference : sensorPb.int_values_container().values()) {
        if (__builtin_add_overflow(value, difference, &value)) {
          throw WrongValueException("Inspector::validateCompressed", "Decompressed integer values must fit into int64");
        }
      }
    }
  }

  // Rule 9: every double value is finite
  for (const auto& sensorPb : dataPb.sensors()) {
    if (sensorPb.has_double_values_container()) {
      checkDoubleValuesFinite(sensorPb.double_values_container().values());
    }
  }

  // Rule 10: timezone offset is between -720 and 840
  checkTimezoneOffset(dataPb.metadata().timezone_offset_min());

  // Rule 11: every photoplethysmograph has a light set
  for (const auto& sensorPb : dataPb.sensors()) {
    checkPhotoplethysmographLight(SensorDecompressor::decompressType(sensorPb));
  }

  // Rule 12: every sensor type that is set has allowed values
  for (const auto& sensorPb : dataPb.sensors()) {
    checkSensorTypeValues(SensorDecompressor::decompressType(sensorPb));
  }

  // C++-specific: the strings of the device are valid UTF-8. Data parsed by protobuf always is; this catches a DataPb that
  // was built by hand, so that PcoreFile::writePcoreBinary does not write a file that cannot be read again.
  const auto& devicePb = dataPb.metadata().device();
  checkDeviceStrings(devicePb.name(), devicePb.manufacturer(), devicePb.id());
}
