///*
//
//Created by Steve Merschel 2025
//
//Copyright © 2025 PREVENTICUS GmbH
//
//Redistribution and use in source and binary forms, with or without modification,
//are permitted provided that the following conditions are met:
//
//1. Redistributions of source code must retain the above copyright notice,
//   this list of conditions and the following disclaimer.
//
//2. Redistributions in binary form must reproduce the above copyright notice,
//   this list of conditions and the following disclaimer in the documentation
//   and/or other materials provided with the distribution.
//
//3. Neither the name of the copyright holder nor the names of its contributors
//   may be used to endorse or promote products derived from this software without
//   specific prior written permission.
//
//THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
//ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
//WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
//DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
//ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
//(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
//LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
//ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
//(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
//SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//
//*/
//
//#include "Deserializer.h"
//#include <numeric>
//#include "Exceptions.h"
//#include "models/Durations.h"
//
//using namespace PCore;
//
//Data Deserializer::deserialize(const DataPb& dataPb, DataForm dataForm) const {
//  Data data;
//
//  if (dataPb.has_header()) {
//    data.metadata = Deserializer::deserialize(dataPb.header());
//  }
//
//  if (dataPb.has_body()) {
//    data.body = Deserializer::deserialize(dataPb.body(), dataForm);
//  }
//
//  return data;
//}
//
//Metadata Deserializer::deserialize(const MetadataPb& headerPb) noexcept {
//  Metadata header;
//
//  if (headerPb.has_pcore_version()) {
//    header.version = Deserializer::deserialize(headerPb.pcore_version());
//  }
//
//  header.timezoneOffsetInMin = headerPb.timezone_offset_min();
//
//  return header;
//}
//
//Version Deserializer::deserialize(const VersionPb& versionPb) noexcept {
//  Version version;
//  version.major = versionPb.major();
//  version.minor = versionPb.minor();
//  version.patch = versionPb.patch();
//  return version;
//}
//
//Body Deserializer::deserialize(const BodyPb& bodyPb, DataForm dataForm) {
//  Body body;
//  body.sensors = Deserializer::protobufToVector<Sensor>(bodyPb.sensors(), dataForm);
//  return body;
//}
//
//Sensor Deserializer::deserialize(const SensorPb& sensorPb, DataForm dataForm) {
//  Sensor sensor;
//
//  if (sensorPb.has_compressed_timestamps_container()) {
//    switch (dataForm) {
//      case DATA_FORM_COMPRESSED: {
//        sensor.timestamps = Deserializer::deserializeToCompressedTimestamps(sensorPb.compressed_timestamps_container());
//        break;
//      }
//      case DATA_FORM_UNCOMPRESSED: {
//        sensor.timestamps = Deserializer::deserializeToUncompressedTimestamps(sensorPb.compressed_timestamps_container());
//        break;
//      }
//    }
//  }
//
//  if (sensorPb.has_uncompressed_timestamps_container()) {
//    switch (dataForm) {
//      case DATA_FORM_COMPRESSED: {
//        sensor.timestamps = Deserializer::deserializeToCompressedTimestamps(sensorPb.uncompressed_timestamps_container().unix_timestamps_ms());
//        break;
//      }
//      case DATA_FORM_UNCOMPRESSED: {
//        sensor.timestamps = Deserializer::protobufToVector<UnixTimestamp>(sensorPb.uncompressed_timestamps_container().unix_timestamps_ms());
//        break;
//      }
//    }
//  }
//
//  if (sensorPb.has_accelerometer_container()) {
//    sensor.channels = Deserializer::protobufToVector<Accelerometer>(sensorPb.accelerometer_container().accelerometers(), dataForm);
//  }
//
//  if (sensorPb.has_photoplethysmograph_container()) {
//    sensor.channels = Deserializer::protobufToVector<Photoplethysmograph>(sensorPb.photoplethysmograph_container().photoplethysmographs(), dataForm);
//  }
//
//  sensor.significantDigits = sensorPb.significant_digits();
//
//  return sensor;
//}
//
//CompressedTimestamps Deserializer::deserializeToCompressedTimestamps(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept {
//  CompressedTimestamps compressedTimestamps;
//  compressedTimestamps.firstUnixTimestampInMs = compressedTimestampsContainerPb.first_unix_timestamp_ms();
//  compressedTimestamps.innerSectionsDurationsInMs = Deserializer::protobufToVector<Duration>(compressedTimestampsContainerPb.inner_sections_durations_ms());
//  compressedTimestamps.outerSectionsDurationsInMs = Deserializer::protobufToVector<Duration>(compressedTimestampsContainerPb.outer_sections_durations_ms());
//  compressedTimestamps.sectionsSizes = Deserializer::protobufToVector<SectionSize>(compressedTimestampsContainerPb.sections_sizes());
//  return compressedTimestamps;
//}
//
//CompressedTimestamps Deserializer::deserializeToCompressedTimestamps(const UnixTimestampsPb& unixTimestampsInMsPb) noexcept {
//  CompressedTimestamps compressedTimestamps;
//
//  const auto sectionIdxs = Deserializer::findSectionIdxs(unixTimestampsInMsPb);
//  const auto numberOfBlocks = sectionIdxs.size();
//
//  /*
//   * SectionIdxs.size = 0 -> no Timestamps are included
//                               return default Values for not set section
//   * SectionIdxs.size = 1 -> case 1 : just one section with one Timestamps
//                               return firstUnixTimestampInMs, outerSectionsDurationsInMs = {0}, innerSectionsDurationsInMs = {0}
//   *                         case 2 : one section with certain amount of Timestamps with same time Durations
//                               return firstUnixTimestampInMs, outerSectionsDurationsInMs = {0}, innerSectionsDurationsInMs with one value
//   (BestCase)
//   * SectionIdxs.size > 1 -> case 1: normal condition (Last section hold at least 2 Timestamps)
//                               return calculated compressed Timestamps
//   *                         case 2: the last section hold just one timestamp
//                               return calculated compressed Timestamps + last innerSectionsDurationsInMs = {0}
//  */
//  if (numberOfBlocks == 0) {
//    return compressedTimestamps;
//  }
//
//  UnixTimestamp firstUnixTimestampInMs = unixTimestampsInMsPb[0];
//  compressedTimestamps.firstUnixTimestampInMs = firstUnixTimestampInMs;
//
//  if (numberOfBlocks == 1) {
//    compressedTimestamps.innerSectionsDurationsInMs.emplace_back(unixTimestampsInMsPb.size() == 1 ? 0 : unixTimestampsInMsPb[1] - firstUnixTimestampInMs);
//    compressedTimestamps.outerSectionsDurationsInMs.push_back(0);
//    compressedTimestamps.sectionsSizes.push_back(unixTimestampsInMsPb.size());  // TODO überlegen ob das richtig ist
//    return compressedTimestamps;
//  }
//
//  Durations outerSectionsDurationsInMs;
//  Durations innerSectionsDurationsInMs;
//  SectionsSizes sectionsSizes;
//
//  outerSectionsDurationsInMs.push_back(0);
//  innerSectionsDurationsInMs.emplace_back(unixTimestampsInMsPb[1] - firstUnixTimestampInMs);
//  const auto numberOfDurations = sectionIdxs.size() - 1;
//  for (size_t i = 1; i <= numberOfDurations; i++) {
//    const SectionIdxPb previousSectionIdx = sectionIdxs[i - 1];
//    const SectionIdxPb currentSectionIdx = sectionIdxs[i];
//    innerSectionsDurationsInMs.emplace_back(unixTimestampsInMsPb[currentSectionIdx + 1] - unixTimestampsInMsPb[currentSectionIdx]);
//    outerSectionsDurationsInMs.emplace_back(unixTimestampsInMsPb[currentSectionIdx] - unixTimestampsInMsPb[previousSectionIdx]);
//    sectionsSizes.emplace_back(currentSectionIdx - previousSectionIdx + 1);  // TODO überlegen ob das richtig ist
//  }
//  const auto lastBlockIdx = sectionIdxs.back();
//  outerSectionsDurationsInMs.emplace_back(unixTimestampsInMsPb[lastBlockIdx] - unixTimestampsInMsPb[sectionIdxs[numberOfBlocks - 2]]);
//  innerSectionsDurationsInMs.emplace_back(unixTimestampsInMsPb.size() - 1 == lastBlockIdx ? 0 : unixTimestampsInMsPb[lastBlockIdx + 1] - unixTimestampsInMsPb[lastBlockIdx]);
//
//  compressedTimestamps.innerSectionsDurationsInMs = innerSectionsDurationsInMs;
//  compressedTimestamps.outerSectionsDurationsInMs = outerSectionsDurationsInMs;
//  compressedTimestamps.sectionsSizes = sectionsSizes;
//
//  return compressedTimestamps;
//}
//
//UnixTimestamps Deserializer::deserializeToUncompressedTimestamps(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept {
//  auto uncompressedUnixTimestampInMs = compressedTimestampsContainerPb.first_unix_timestamp_ms();
//  const auto& outerSectionsDurationsInMs = compressedTimestampsContainerPb.outer_sections_durations_ms();
//  const auto& innerSectionsDurationsInMs = compressedTimestampsContainerPb.inner_sections_durations_ms();
//  const auto& sectionsSizes = compressedTimestampsContainerPb.sections_sizes();
//
//  const auto numberOfUnixTimestamps = std::accumulate(sectionsSizes.begin(), sectionsSizes.end(), static_cast<size_t>(0));
//  UnixTimestamps unixTimestampsInMs;
//  unixTimestampsInMs.reserve(numberOfUnixTimestamps);
//
//  const auto numberOfSections = sectionsSizes.size();
//  for (int i = 0; i < numberOfSections; i++) {  // int i, since protobuf works internally with int
//    uncompressedUnixTimestampInMs += outerSectionsDurationsInMs[i];
//    const auto numberOfCompressedValues = sectionsSizes[i];
//    for (size_t j = 0; j < numberOfCompressedValues; j++) {
//      unixTimestampsInMs.emplace_back(uncompressedUnixTimestampInMs + j * innerSectionsDurationsInMs[i]);
//    }
//  }
//  return unixTimestampsInMs;
//}
//
//Photoplethysmograph Deserializer::deserialize(const PhotoplethysmographPb& photoplethysmographPb, DataForm dataForm) {
//  Photoplethysmograph photoplethysmograph;
//
//  if (photoplethysmographPb.has_uncompressed_values_container()) {
//    switch (dataForm) {
//      case DATA_FORM_UNCOMPRESSED: {
//        photoplethysmograph.values = Deserializer::protobufToVector<UncompressedValue>(photoplethysmographPb.uncompressed_values_container().values());
//        break;
//      }
//      case DATA_FORM_COMPRESSED: {
//        photoplethysmograph.values = Deserializer::deserializeToCompressedValues(photoplethysmographPb.uncompressed_values_container().values());
//        break;
//      }
//    }
//  }
//
//  if (photoplethysmographPb.has_compressed_values_container()) {
//    switch (dataForm) {
//      case DATA_FORM_UNCOMPRESSED: {
//        photoplethysmograph.values = Deserializer::deserializeToUncompressedValues(photoplethysmographPb.compressed_values_container().values());
//        break;
//      }
//      case DATA_FORM_COMPRESSED: {
//        photoplethysmograph.values = Deserializer::protobufToVector<Value>(photoplethysmographPb.compressed_values_container().values());
//        break;
//      }
//    }
//  }
//
//  if (photoplethysmographPb.has_wavelength_nm()) {
//    photoplethysmograph.light = photoplethysmographPb.wavelength_nm();
//  }
//
//  if (photoplethysmographPb.has_color()) {
//    photoplethysmograph.light = photoplethysmographPb.color();
//  }
//
//  return photoplethysmograph;
//}
//
//Accelerometer Deserializer::deserialize(const AccelerometerPb& accelerometerPb, DataForm dataForm) {
//  Accelerometer accelerometer;
//
//  if (accelerometerPb.has_uncompressed_values_container()) {
//    switch (dataForm) {
//      case DATA_FORM_UNCOMPRESSED: {
//        accelerometer.values = Deserializer::protobufToVector<UncompressedValue>(accelerometerPb.uncompressed_values_container().values());
//        break;
//      }
//      case DATA_FORM_COMPRESSED: {
//        accelerometer.values = Deserializer::deserializeToCompressedValues(accelerometerPb.uncompressed_values_container().values());
//        break;
//      }
//    }
//  }
//
//  if (accelerometerPb.has_compressed_values_container()) {
//    switch (dataForm) {
//      case DATA_FORM_UNCOMPRESSED: {
//        accelerometer.values = Deserializer::deserializeToUncompressedValues(accelerometerPb.compressed_values_container().values());
//        break;
//      }
//      case DATA_FORM_COMPRESSED: {
//        accelerometer.values = Deserializer::protobufToVector<Value>(accelerometerPb.compressed_values_container().values());
//        break;
//      }
//    }
//  }
//
//  accelerometer.type = accelerometerPb.type();
//  return accelerometer;
//}
//
//template <typename T, typename P, typename... Args>
//std::vector<T> Deserializer::protobufToVector(const P& valuesPb, const Args&... args) {
//  std::vector<T> vector;
//  vector.reserve(valuesPb.size());
//  if constexpr (std::is_same_v<T, int32_t> || std::is_same_v<T, uint32_t> || std::is_same_v<T, uint64_t> || std::is_same_v<T, size_t>) {
//    for (const auto& valuePb : valuesPb) {
//      vector.push_back(valuePb);
//    }
//  } else {
//    for (const auto& valuePb : valuesPb) {
//      vector.emplace_back(Deserializer::deserialize(valuePb, args...));
//    }
//  }
//  return vector;
//}
//
//SectionIdxsPb Deserializer::findSectionIdxs(const UnixTimestampsPb& unixTimestampsInMsPb) noexcept {
//  SectionIdxsPb sectionIdxsPb;
//  Duration referenceTimeDurationInMs = 0;
//  bool isNewBlock = true;
//  sectionIdxsPb.push_back(0);
//  const auto numberOfElements = unixTimestampsInMsPb.size();
//  for (int i = 1; i < numberOfElements; i++) {  // int i, since protobuf works internally with int
//    const auto timeDurationInMs = unixTimestampsInMsPb[i] - unixTimestampsInMsPb[i - 1];
//    if (isNewBlock) {
//      referenceTimeDurationInMs = timeDurationInMs;
//      isNewBlock = false;
//    }
//    if (timeDurationInMs != referenceTimeDurationInMs) {
//      sectionIdxsPb.push_back(i);
//      isNewBlock = true;
//    }
//  }
//  return sectionIdxsPb;
//}
//
//UncompressedValues Deserializer::deserializeToUncompressedValues(const CompressedValuesPb& compressedValuesPb) noexcept {
//  UncompressedValues uncompressedValues;
//  const auto sizeCompressedValuesPb = compressedValuesPb.size();
//  uncompressedValues.reserve(sizeCompressedValuesPb);
//  UncompressedValue uncompressedValue = 0;
//  for (const auto compressedValuePb : compressedValuesPb) {
//    uncompressedValue += compressedValuePb;
//    uncompressedValues.push_back(uncompressedValue);
//  }
//  return uncompressedValues;
//}
//
//Values Deserializer::deserializeToCompressedValues(const UncompressedValuesPb& uncompressedValuesPb) {
//  Values compressedValues;
//  if (uncompressedValuesPb.empty()) {
//    return compressedValues;
//  }
//  const auto sizeUncompressedValuesPb = uncompressedValuesPb.size();
//  compressedValues.reserve(sizeUncompressedValuesPb);
//  auto maxValue = static_cast<Value>(std::numeric_limits<Value>::max());
//  if (uncompressedValuesPb[0] <= maxValue) {
//    compressedValues.push_back(static_cast<Value>(uncompressedValuesPb[0]));
//  } else {
//    throw InvalidCastException("Deserializer::deserializeToCompressedValues", "uncompressedValuesPb[0]");
//  }
//
//  for (int i = 1; i < sizeUncompressedValuesPb; i++) {  // int i, since protobuf works internally with int
//    const auto differencePb = static_cast<int64_t>(uncompressedValuesPb[i]) - static_cast<int64_t>(uncompressedValuesPb[i - 1]);
//    if (differencePb <= maxValue) {
//      compressedValues.push_back(static_cast<Value>(differencePb));
//    } else {
//      throw InvalidCastException("Deserializer::deserializeToCompressedValues", "differencePb");
//    }
//  }
//  return compressedValues;
//}
