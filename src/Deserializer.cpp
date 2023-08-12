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

#include <numeric>
#include "Deserializer.h"
#include "models/Differences.h"
#include "Exceptions.h"

using namespace PCore;

Data Deserializer::deserialize(const DataPb& dataPb, DataForm dataForm) const {
  Data data;

  if (dataPb.has_header()) {
    data.header = Deserializer::deserialize(dataPb.header());
  }

  if (dataPb.has_body()) {
    data.body = Deserializer::deserialize(dataPb.body(), dataForm);
  }

  return data;
}

Header Deserializer::deserialize(const HeaderPb& headerPb) noexcept {
  Header header;

  if (headerPb.has_pcore_version()) {
    header.version = Deserializer::deserialize(headerPb.pcore_version());
  }

  header.timezoneOffsetInMin = headerPb.timezone_offset_min();

  return header;
}

Version Deserializer::deserialize(const VersionPb& versionPb) noexcept {
  Version version;
  version.major = versionPb.major();
  version.minor = versionPb.minor();
  version.patch = versionPb.patch();
  return version;
}

Body Deserializer::deserialize(const BodyPb& bodyPb, DataForm dataForm) {
  Body body;
  body.sensors = Deserializer::protobufToVector<Sensor>(bodyPb.sensors(), dataForm);
  return body;
}

Sensor Deserializer::deserialize(const SensorPb& sensorPb, DataForm dataForm) {
  Sensor sensor;

  if (sensorPb.has_compressed_timestamps_container()) {
    switch (dataForm) {
      case DATA_FORM_COMPRESSED: {
        sensor.timestamps = Deserializer::deserializeToCompressedTimestamps(sensorPb.compressed_timestamps_container());
        break;
      }
      case DATA_FORM_UNCOMPRESSED: {
        sensor.timestamps = Deserializer::deserializeToUncompressedTimestamps(sensorPb.compressed_timestamps_container());
        break;
      }
    }
  }

  if (sensorPb.has_uncompressed_timestamps_container()) {
    switch (dataForm) {
      case DATA_FORM_COMPRESSED: {
        sensor.timestamps = Deserializer::deserializeToCompressedTimestamps(sensorPb.uncompressed_timestamps_container().unix_timestamps_ms());
        break;
      }
      case DATA_FORM_UNCOMPRESSED: {
        sensor.timestamps = Deserializer::protobufToVector<unixTimestamp>(sensorPb.uncompressed_timestamps_container().unix_timestamps_ms());
        break;
      }
    }
  }

  if (sensorPb.has_accelerometer_container()) {
    sensor.channels = Deserializer::protobufToVector<Accelerometer>(sensorPb.accelerometer_container().accelerometers(), dataForm);
  }

  if (sensorPb.has_photoplethysmograph_container()) {
    sensor.channels = Deserializer::protobufToVector<Photoplethysmograph>(sensorPb.photoplethysmograph_container().photoplethysmographs(), dataForm);
  }

  sensor.significantDigits = sensorPb.significant_digits();

  return sensor;
}

CompressedTimestamps Deserializer::deserializeToCompressedTimestamps(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept {
  CompressedTimestamps compressedTimestamps;
  compressedTimestamps.firstUnixTimestampInMs = compressedTimestampsContainerPb.first_unix_timestamp_ms();
  compressedTimestamps.innerSectionsDifferencesInMs = Deserializer::protobufToVector<difference>(compressedTimestampsContainerPb.inner_sections_differences_ms());
  compressedTimestamps.outerSectionsDifferencesInMs = Deserializer::protobufToVector<difference>(compressedTimestampsContainerPb.outer_sections_differences_ms());
  compressedTimestamps.sectionsSizes = Deserializer::protobufToVector<sectionSize>(compressedTimestampsContainerPb.sections_sizes());
  return compressedTimestamps;
}

CompressedTimestamps Deserializer::deserializeToCompressedTimestamps(const UnixTimestampsPb& unixTimestampsInMsPb) noexcept {
  CompressedTimestamps compressedTimestamps;

  const auto sectionIdxs = Deserializer::findSectionIdxs(unixTimestampsInMsPb);
  const auto numberOfBlocks = sectionIdxs.size();

  /*
   * sectionIdxs.size = 0 -> no timestamps are included
                               return default Values for not set section
   * sectionIdxs.size = 1 -> case 1 : just one section with one timestamps
                               return firstUnixTimestampInMs, outerSectionsDifferencesInMs = {0}, innerSectionsDifferencesInMs = {0}
   *                         case 2 : one section with certain amount of timestamps with same time differences
                               return firstUnixTimestampInMs, outerSectionsDifferencesInMs = {0}, innerSectionsDifferencesInMs with one value (BestCase)
   * sectionIdxs.size > 1 -> case 1: normal condition (Last section hold at least 2 timestamps)
                               return calculated compressed Timestamps
   *                         case 2: the last section hold just one timestamp
                               return calculated compressed Timestamps + last innerSectionsDifferencesInMs = {0}
  */
  if (numberOfBlocks == 0) {
    return compressedTimestamps;
  }

  unixTimestamp firstUnixTimestampInMs = unixTimestampsInMsPb[0];

  if (numberOfBlocks == 1) {
    compressedTimestamps.firstUnixTimestampInMs = firstUnixTimestampInMs;
    compressedTimestamps.innerSectionsDifferencesInMs.emplace_back(unixTimestampsInMsPb.size() == 1 ? 0 : unixTimestampsInMsPb[1] - firstUnixTimestampInMs);
    compressedTimestamps.outerSectionsDifferencesInMs.push_back(0);
    compressedTimestamps.sectionsSizes.push_back(unixTimestampsInMsPb.size()); // TODO überlegen ob das richtig ist
    return compressedTimestamps;
  }

  differences outerSectionsDifferencesInMs;
  differences innerSectionsDifferencesInMs;
  sectionsSizes sectionsSizes;

  outerSectionsDifferencesInMs.push_back(0);
  innerSectionsDifferencesInMs.emplace_back(unixTimestampsInMsPb[1] - firstUnixTimestampInMs);
  const auto numberOfDifferences = sectionIdxs.size() - 1;
  for (size_t i = 1; i < numberOfDifferences; i++) {
    const sectionIdxPB previousSectionIdx = sectionIdxs[i - 1];
    const sectionIdxPB currentSectionIdx = sectionIdxs[i];
    innerSectionsDifferencesInMs.emplace_back(unixTimestampsInMsPb[currentSectionIdx + 1] - unixTimestampsInMsPb[currentSectionIdx]);
    outerSectionsDifferencesInMs.emplace_back(unixTimestampsInMsPb[currentSectionIdx] - unixTimestampsInMsPb[previousSectionIdx]);
    sectionsSizes.emplace_back(currentSectionIdx - previousSectionIdx + 1); // TODO überlegen ob das richtig ist
  }
  const auto lastBlockIdx = sectionIdxs.back();
  outerSectionsDifferencesInMs.emplace_back(unixTimestampsInMsPb[lastBlockIdx] - unixTimestampsInMsPb[sectionIdxs[numberOfBlocks - 2]]);
  innerSectionsDifferencesInMs.emplace_back(
      unixTimestampsInMsPb.size() - 1 == lastBlockIdx ? 0 : unixTimestampsInMsPb[lastBlockIdx + 1] - unixTimestampsInMsPb[lastBlockIdx]);

  compressedTimestamps.firstUnixTimestampInMs = firstUnixTimestampInMs;
  compressedTimestamps.innerSectionsDifferencesInMs = innerSectionsDifferencesInMs;
  compressedTimestamps.outerSectionsDifferencesInMs = outerSectionsDifferencesInMs;
  compressedTimestamps.sectionsSizes = sectionsSizes;

  return compressedTimestamps;
}

unixTimestamps Deserializer::deserializeToUncompressedTimestamps(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept {

  auto uncompressedUnixTimestampInMs = compressedTimestampsContainerPb.first_unix_timestamp_ms();
  const auto& outerSectionsDifferencesInMs = compressedTimestampsContainerPb.outer_sections_differences_ms();
  const auto& innerSectionsDifferencesInMs = compressedTimestampsContainerPb.inner_sections_differences_ms();
  const auto& sectionsSizes = compressedTimestampsContainerPb.sections_sizes();

  const auto numberOfUnixTimestamps = std::accumulate(sectionsSizes.begin(), sectionsSizes.end(),static_cast<size_t>(0));
  unixTimestamps unixTimestampsInMs;
  unixTimestampsInMs.reserve(numberOfUnixTimestamps);

  const auto numberOfSections = sectionsSizes.size();
  for (int i = 0; i < numberOfSections; i++) { // int i, since protobuf works internally with int
    uncompressedUnixTimestampInMs += outerSectionsDifferencesInMs[i];
    const auto numberOfCompressedValues = sectionsSizes[i];
    for (size_t j = 0; j < numberOfCompressedValues; j++) {
      unixTimestampsInMs.emplace_back(uncompressedUnixTimestampInMs + j * innerSectionsDifferencesInMs[i]);
    }
  }
  return unixTimestampsInMs;

}

Photoplethysmograph Deserializer::deserialize(const PhotoplethysmographPb& photoplethysmographPb, DataForm dataForm) {
  Photoplethysmograph photoplethysmograph;

  if (photoplethysmographPb.has_uncompressed_values_container()) {
    switch (dataForm) {
      case DATA_FORM_UNCOMPRESSED: {
        photoplethysmograph.values = Deserializer::protobufToVector<uncompressedValue>(photoplethysmographPb.uncompressed_values_container().values());
        break;
      }
      case DATA_FORM_COMPRESSED: {
        photoplethysmograph.values = Deserializer::deserializeToCompressedValues(photoplethysmographPb.uncompressed_values_container().values());
        break;
      }
    }
  }

  if (photoplethysmographPb.has_compressed_values_container()) {
    switch (dataForm) {
      case DATA_FORM_UNCOMPRESSED: {
        photoplethysmograph.values = Deserializer::deserializeToUncompressedValues(photoplethysmographPb.compressed_values_container().values());
        break;
      }
      case DATA_FORM_COMPRESSED: {
        photoplethysmograph.values =
            Deserializer::protobufToVector<compressedValue>(photoplethysmographPb.compressed_values_container().values());
        break;
      }
    }
  }

  if (photoplethysmographPb.has_wavelength_nm()) {
    photoplethysmograph.light = photoplethysmographPb.wavelength_nm();
  }

  if (photoplethysmographPb.has_color()) {
    photoplethysmograph.light = photoplethysmographPb.color();
  }

  return photoplethysmograph;
}

Accelerometer Deserializer::deserialize(const AccelerometerPb& accelerometerPb, DataForm dataForm) {
  Accelerometer accelerometer;

  if (accelerometerPb.has_uncompressed_values_container()) {
    switch (dataForm) {
      case DATA_FORM_UNCOMPRESSED: {
        accelerometer.values = Deserializer::protobufToVector<uncompressedValue>(accelerometerPb.uncompressed_values_container().values());
        break;
      }
      case DATA_FORM_COMPRESSED: {
        accelerometer.values = Deserializer::deserializeToCompressedValues(accelerometerPb.uncompressed_values_container().values());
        break;
      }
    }
  }

  if (accelerometerPb.has_compressed_values_container()) {
    switch (dataForm) {
      case DATA_FORM_UNCOMPRESSED: {
        accelerometer.values = Deserializer::deserializeToUncompressedValues(accelerometerPb.compressed_values_container().values());
        break;
      }
      case DATA_FORM_COMPRESSED: {
        accelerometer.values = Deserializer::protobufToVector<compressedValue>(accelerometerPb.compressed_values_container().values());
        break;
      }
    }
  }

  accelerometer.type = accelerometerPb.type();
  return accelerometer;
}

template <typename T, typename P, typename... Args>
std::vector<T> Deserializer::protobufToVector(const P& valuesPb, const Args&... args) {
  std::vector<T> vector;
  vector.reserve(valuesPb.size());
  if constexpr (std::is_same_v<T, int32_t> || std::is_same_v<T, uint32_t> || std::is_same_v<T, uint64_t> || std::is_same_v<T, size_t>) {
    for (const auto& valuePb : valuesPb) {
      vector.push_back(valuePb);
    }
  } else {
    for (const auto& valuePb : valuesPb) {
      vector.emplace_back(Deserializer::deserialize(valuePb, args...));
    }
  }
  return vector;
}

sectionIdxsPB Deserializer::findSectionIdxs(const UnixTimestampsPb& unixTimestampsInMsPb) noexcept {
  sectionIdxsPB sectionIdxsPb;
  difference referenceTimeDifferenceInMs = 0;
  bool isNewBlock = true;
  sectionIdxsPb.push_back(0);
  const auto numberOfElements = unixTimestampsInMsPb.size();
  for (int i = 1; i < numberOfElements; i++) { // int i, since protobuf works internally with int
    const auto timeDifferenceInMs = unixTimestampsInMsPb[i] - unixTimestampsInMsPb[i - 1];
    if (isNewBlock) {
      referenceTimeDifferenceInMs = timeDifferenceInMs;
      isNewBlock = false;
    }
    if (timeDifferenceInMs != referenceTimeDifferenceInMs) {
      sectionIdxsPb.push_back(i);
      isNewBlock = true;
    }
  }
  return sectionIdxsPb;
}

uncompressedValues Deserializer::deserializeToUncompressedValues(const CompressedValuesPb& compressedValuesPb) noexcept {
  uncompressedValues uncompressedValues;
  const auto sizeCompressedValuesPb = compressedValuesPb.size();
  uncompressedValues.reserve(sizeCompressedValuesPb);
  uncompressedValue uncompressedValue = 0;
  for ( const auto compressedValuePb : compressedValuesPb) {
    uncompressedValue += compressedValuePb;
    uncompressedValues.push_back(uncompressedValue);
  }
  return uncompressedValues;
}

compressedValues Deserializer::deserializeToCompressedValues(const UncompressedValuesPb& uncompressedValuesPb) {
    compressedValues compressedValues;
    if (uncompressedValuesPb.empty()) {
      return compressedValues;
    }
    const auto sizeUncompressedValuesPb = uncompressedValuesPb.size();
    compressedValues.reserve(sizeUncompressedValuesPb);

    if (uncompressedValuesPb[0] <= static_cast<unsigned int>(std::numeric_limits<compressedValue>::max())) {
      compressedValues.push_back(static_cast<compressedValue>(uncompressedValuesPb[0]));
    } else {
      throw InvalidCastException("Deserializer::deserializeToCompressedValues", "uncompressedValuesPb[0]");
    }

    for (int i = 1; i < sizeUncompressedValuesPb; i++) { // int i, since protobuf works internally with int
      const auto differencePb = uncompressedValuesPb[i] - uncompressedValuesPb[i-1];
      if (differencePb <= static_cast<unsigned int>(std::numeric_limits<compressedValue>::max())) {
      compressedValues.push_back(static_cast<compressedValue>(differencePb));
      } else {
        throw InvalidCastException("Deserializer::deserializeToCompressedValues", "differencePb");
      }
    }
    return compressedValues;
}
