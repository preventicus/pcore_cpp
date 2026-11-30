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
#include "compressor/TimestampsCompressor.h"
#include "decompressor/SensorDecompressor.h"

using namespace PCore;

namespace {
  constexpr int64_t UINT32_MAX_VALUE = std::numeric_limits<uint32_t>::max();
  constexpr int64_t INT64_MAX_VALUE = std::numeric_limits<int64_t>::max();
  constexpr TimezoneOffset MIN_TIMEZONE_OFFSET_MIN = -720;
  constexpr TimezoneOffset MAX_TIMEZONE_OFFSET_MIN = 840;
  constexpr Wavelength MIN_PHOTOPLETHYSMOGRAPH_WAVELENGTH_NM = 350;
  constexpr Wavelength MAX_PHOTOPLETHYSMOGRAPH_WAVELENGTH_NM = 1000;
  constexpr Channel MAX_ELECTROCARDIOGRAM_CHANNEL = 22;

  size_t numberOfValues(const SensorPb& sensorPb) noexcept {
    if (sensorPb.has_int_values_container()) {
      return sensorPb.int_values_container().values_size();
    }
    if (sensorPb.has_double_values_container()) {
      return sensorPb.double_values_container().values_size();
    }
    return 0;
  }

  template <typename DoubleRange>
  void checkDoubleValuesFinite(const DoubleRange& values) {
    for (const double value : values) {
      if (!std::isfinite(value)) {
        throw WrongValueException("Inspector::checkDoubleValuesFinite", "Double values must be finite");
      }
    }
  }

  void checkTimezoneOffset(const TimezoneOffset timezoneOffsetInMin) {
    if (timezoneOffsetInMin < MIN_TIMEZONE_OFFSET_MIN || timezoneOffsetInMin > MAX_TIMEZONE_OFFSET_MIN) {
      throw WrongValueException("Inspector::checkTimezoneOffset", "TimezoneOffset must be between -720 and 840");
    }
  }

  void checkPhotoplethysmographLight(const SensorType& type) {
    if (holds<Photoplethysmograph>(type) && !std::get<Photoplethysmograph>(*type).light.has_value()) {
      throw InvalidDataException("Inspector::checkPhotoplethysmographLight", "Photoplethysmograph light must be color or wavelength");
    }
  }

  /*
   * Checks the allowed values of a sensor type as defined in the section "Allowed sensor values" of the pcore specification.
   * Sensors without sensor type are not checked.
   */
  void checkSensorTypeValues(const SensorType& type) {
    if (holds<Photoplethysmograph>(type)) {
      const auto& photoplethysmograph = std::get<Photoplethysmograph>(*type);
      if (photoplethysmograph.lightHolds<Color>()) {
        const auto color = std::get<Color>(*photoplethysmograph.light);
        if (color != Color::Data_Sensor_Photoplethysmograph_Color_COLOR_RED && color != Color::Data_Sensor_Photoplethysmograph_Color_COLOR_GREEN &&
            color != Color::Data_Sensor_Photoplethysmograph_Color_COLOR_BLUE) {
          throw WrongValueException("Inspector::checkSensorTypeValues", "Photoplethysmograph color should be RED, GREEN or BLUE");
        }
      }
      if (photoplethysmograph.lightHolds<Wavelength>()) {
        const auto wavelengthNm = std::get<Wavelength>(*photoplethysmograph.light);
        if (wavelengthNm < MIN_PHOTOPLETHYSMOGRAPH_WAVELENGTH_NM || wavelengthNm > MAX_PHOTOPLETHYSMOGRAPH_WAVELENGTH_NM) {
          throw WrongValueException("Inspector::checkSensorTypeValues", "Photoplethysmograph wavelength should be between 350 and 1000");
        }
      }
    }
    if (holds<Accelerometer>(type) && std::get<Accelerometer>(*type).type == AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_UNSPECIFIED) {
      throw WrongValueException("Inspector::checkSensorTypeValues", "Accelerometer type must not be UNSPECIFIED");
    }
    if (holds<Electrocardiogram>(type) && std::get<Electrocardiogram>(*type).channel > MAX_ELECTROCARDIOGRAM_CHANNEL) {
      throw WrongValueException("Inspector::checkSensorTypeValues", "Electrocardiogram channel should be smaller or equal to 22");
    }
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
}  // namespace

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
  const auto& container = dataPb.compressed_timestamps_container();
  const int numberOfSections = container.sections_sizes_size();
  uint64_t lastUnixTimestamp = container.first_unix_timestamp_ms();
  if (numberOfSections == 0) {
    return static_cast<UnixTimestamp>(lastUnixTimestamp);
  }
  // 64-bit arithmetic: the product of two uint32 values does not fit into 32 bit
  for (int i = 1; i < numberOfSections; i++) {
    lastUnixTimestamp += container.outer_sections_durations_ms(i);
  }
  lastUnixTimestamp += static_cast<uint64_t>(container.inner_sections_durations_ms(numberOfSections - 1)) * (static_cast<uint64_t>(container.sections_sizes(numberOfSections - 1)) - 1);
  return static_cast<UnixTimestamp>(lastUnixTimestamp);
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
  const auto& timestamps = data.timestamps;
  const auto numberOfUnixTimestamps = timestamps.size();

  // Rule 1: at least one unix timestamp and at least one sensor
  if (numberOfUnixTimestamps == 0 || data.sensors.empty()) {
    throw InvalidDataException("Inspector::validateDecompressed", "Data must hold at least one unix timestamp and at least one sensor");
  }

  // Rule 2: every sensor has as many values as there are unix timestamps
  for (const auto& sensor : data.sensors) {
    if (sensor.numberOfValues() != numberOfUnixTimestamps) {
      throw InvalidDataException("Inspector::validateDecompressed", "Number of unix timestamps should be equal to the number of data points");
    }
  }

  // Rule 3: unix timestamps are strictly increasing
  for (size_t i = 1; i < numberOfUnixTimestamps; i++) {
    if (!(timestamps[i] > timestamps[i - 1])) {
      throw InvalidDataException("Inspector::validateDecompressed", "Unix timestamps must be strictly increasing");
    }
  }

  // Rule 4: no unix timestamp is negative. The timestamps are strictly increasing, so checking the first one is sufficient.
  if (timestamps[0] < 0) {
    throw WrongValueException("Inspector::validateDecompressed", "Unix timestamps must not be negative");
  }

  // Rule 5: every resulting inner and outer section duration fits into uint32.
  // The durations are taken from the compressor, so that the formula of the specification exists only once.
  // They cannot overflow int64, since the timestamps are strictly increasing and not negative (rules 3 and 4).
  const auto compressedTimestamps = TimestampsCompressor::compress(timestamps);
  for (const auto& sectionsDurations : {compressedTimestamps.innerSectionsDurationsInMs, compressedTimestamps.outerSectionsDurationsInMs}) {
    for (const auto sectionDuration : sectionsDurations) {
      if (sectionDuration > UINT32_MAX_VALUE) {
        throw WrongValueException("Inspector::validateDecompressed", "Section durations must fit into uint32");
      }
    }
  }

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
}

void Inspector::validateCompressed(const DataPb& dataPb) {
  // Rule 1: compressed timestamps with at least one section and at least one sensor
  if (!dataPb.has_compressed_timestamps_container() || dataPb.compressed_timestamps_container().sections_sizes().empty() || dataPb.sensors().empty()) {
    throw InvalidDataException("Inspector::validateCompressed", "Data must hold compressed timestamps with at least one section and at least one sensor");
  }

  const auto& container = dataPb.compressed_timestamps_container();
  const auto& outerSectionsDurations = container.outer_sections_durations_ms();
  const auto& innerSectionsDurations = container.inner_sections_durations_ms();
  const auto& sectionsSizes = container.sections_sizes();
  const int numberOfSections = sectionsSizes.size();

  // Rule 2: the three vectors of the timestamps container have the same length
  if (outerSectionsDurations.size() != numberOfSections || innerSectionsDurations.size() != numberOfSections) {
    throw InvalidDataException("Inspector::validateCompressed", "Vectors in compressed_timestamps_container must have the same length");
  }

  // Rule 3: every sensor has as many values as the sum of sections_sizes.
  // The sum is calculated with 64 bit, since in 32 bit manipulated sections sizes could wrap around to a small number.
  uint64_t numberOfUnixTimestamps = 0;
  for (const uint32_t sectionSize : sectionsSizes) {
    numberOfUnixTimestamps += sectionSize;
  }
  for (const auto& sensorPb : dataPb.sensors()) {
    if (numberOfValues(sensorPb) != numberOfUnixTimestamps) {
      throw InvalidDataException("Inspector::validateCompressed", "Number of unix timestamps should be equal to the number of data points");
    }
  }

  // Rule 4: all sections sizes are greater than 0
  for (const uint32_t sectionSize : sectionsSizes) {
    if (sectionSize == 0) {
      throw InvalidDataException("Inspector::validateCompressed", "Any value in sections_sizes must be greater than 0");
    }
  }

  // Rule 5: the first outer section duration is 0
  if (outerSectionsDurations[0] != 0) {
    throw InvalidDataException("Inspector::validateCompressed", "First value in outer_sections_durations_ms must always be 0");
  }

  // Rule 6: sections do not overlap, i.e. every other outer section duration is greater than the duration covered by the
  // previous section. The product is calculated with 64 bit, the sections sizes are greater than 0 (rule 4).
  for (int i = 1; i < numberOfSections; i++) {
    const uint64_t previousSectionDuration = (static_cast<uint64_t>(sectionsSizes[i - 1]) - 1) * innerSectionsDurations[i - 1];
    if (!(outerSectionsDurations[i] > previousSectionDuration)) {
      throw InvalidDataException("Inspector::validateCompressed", "Sections in compressed_timestamps_container must not overlap");
    }
  }

  // Rule 7: an inner section duration is 0 if and only if its section consists of a single timestamp
  for (int i = 0; i < numberOfSections; i++) {
    if ((innerSectionsDurations[i] == 0) != (sectionsSizes[i] == 1)) {
      throw InvalidDataException("Inspector::validateCompressed", "inner_sections_durations_ms must be 0 exactly for sections with a single timestamp");
    }
  }

  // C++-specific: every decompressed unix timestamp fits into the signed 64-bit UnixTimestamp.
  // The timestamps are strictly increasing (rules 5 to 7), so checking the last one is sufficient. It is calculated with
  // 128 bit, which cannot overflow: at most 2^31 sections contribute at most 2^64 each.
  unsigned __int128 lastUnixTimestamp = container.first_unix_timestamp_ms();
  for (int i = 1; i < numberOfSections; i++) {
    lastUnixTimestamp += outerSectionsDurations[i];
  }
  lastUnixTimestamp += static_cast<unsigned __int128>(innerSectionsDurations[numberOfSections - 1]) * (sectionsSizes[numberOfSections - 1] - 1);
  if (lastUnixTimestamp > static_cast<unsigned __int128>(INT64_MAX_VALUE)) {
    throw WrongValueException("Inspector::validateCompressed", "Decompressed unix timestamps must fit into int64");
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
}
