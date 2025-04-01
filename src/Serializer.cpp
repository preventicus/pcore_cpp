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

#include "Serializer.h"
#include "Exceptions.h"
#include "pcoreConfig.h"

using namespace PCore;

DataPb Serializer::serialize(sensors sensors, timezoneOffset timezoneOffsetInMin, DataForm dataForm) const {
  DataPb dataPb;

  auto* headerPb = new HeaderPb();
  Serializer::serialize(headerPb, timezoneOffsetInMin);
  dataPb.set_allocated_header(headerPb);

  auto* bodyPb = new BodyPb();
  Serializer::serialize(bodyPb, sensors, dataForm);
  dataPb.set_allocated_body(bodyPb);
  return dataPb;
}

void Serializer::serialize(HeaderPb* headerPb, timezoneOffset timezoneOffsetInMin) {
  if (840 <= timezoneOffsetInMin || timezoneOffsetInMin <= -720) {
    throw WrongValueException("Serializer::serialize", "timezoneOffset must be between -720 and 840");
  }
  headerPb->set_timezone_offset_min(timezoneOffsetInMin);
  auto* versionPb = new VersionPb();
  Serializer::serialize(versionPb);
  headerPb->set_allocated_pcore_version(versionPb);
}

void Serializer::serialize(VersionPb* versionPb) {
  versionPb->set_major(PCORE_VERSION_MAJOR);
  versionPb->set_minor(PCORE_VERSION_MINOR);
  versionPb->set_patch(PCORE_VERSION_PATCH);
}

void Serializer::serialize(BodyPb* bodyPb, const sensors& sensors, DataForm dataForm) {
  for (const auto& sensor : sensors) {
    auto* sensorPb = bodyPb->add_sensors();
    Serializer::serialize(sensorPb, sensor, dataForm);
  }
}

void Serializer::serialize(SensorPb* sensorPb, const Sensor& sensor, DataForm dataForm) {
  if (sensor.timestampsHolds<CompressedTimestamps>()) {
    switch (dataForm) {
      case DATA_FORM_UNCOMPRESSED: {
        auto* uncompressedTimestampsContainerPb = new UncompressedTimestampsContainerPb();
        Serializer::serialize(uncompressedTimestampsContainerPb, std::get<CompressedTimestamps>(*sensor.timestamps));
        sensorPb->set_allocated_uncompressed_timestamps_container(uncompressedTimestampsContainerPb);
        break;
      }
      case DATA_FORM_COMPRESSED: {
        auto* compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
        Serializer::serialize(compressedTimestampsContainerPb, std::get<CompressedTimestamps>(*sensor.timestamps));
        sensorPb->set_allocated_compressed_timestamps_container(compressedTimestampsContainerPb);
        break;
      }
    }
  }

  if (sensor.timestampsHolds<unixTimestamps>()) {
    switch (dataForm) {
      case DATA_FORM_UNCOMPRESSED: {
        auto* uncompressedTimestampsContainerPb = new UncompressedTimestampsContainerPb();
        Serializer::serialize(uncompressedTimestampsContainerPb, std::get<unixTimestamps>(*sensor.timestamps));
        sensorPb->set_allocated_uncompressed_timestamps_container(uncompressedTimestampsContainerPb);
        break;
      }
      case DATA_FORM_COMPRESSED: {
        auto* compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
        Serializer::serialize(compressedTimestampsContainerPb, std::get<unixTimestamps>(*sensor.timestamps));
        sensorPb->set_allocated_compressed_timestamps_container(compressedTimestampsContainerPb);
        break;
      }
    }
  }

  if (sensor.channelsHolds<accelerometers>()) {
    auto* accelerometerContainerPb = new AccelerometerContainerPb();
    Serializer::serialize(accelerometerContainerPb, std::get<accelerometers>(*sensor.channels), dataForm);
    sensorPb->set_allocated_accelerometer_container(accelerometerContainerPb);
  }

  if (sensor.channelsHolds<photoplethysmographs>()) {
    auto* photoplethysmographContainerPb = new PhotoplethysmographContainerPb();
    Serializer::serialize(photoplethysmographContainerPb, std::get<photoplethysmographs>(*sensor.channels), dataForm);
    sensorPb->set_allocated_photoplethysmograph_container(photoplethysmographContainerPb);
  }

  sensorPb->set_significant_digits(sensor.significantDigits);
}

void Serializer::serialize(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const CompressedTimestamps& compressedTimestamps) {
  compressedTimestampsContainerPb->set_first_unix_timestamp_ms(compressedTimestamps.firstUnixTimestampInMs);

  for (const auto outerSectionDifferenceInMs : compressedTimestamps.outerSectionsDifferencesInMs) {
    compressedTimestampsContainerPb->add_outer_sections_differences_ms(outerSectionDifferenceInMs);
  }

  for (const auto innerSectionDifferenceInMs : compressedTimestamps.innerSectionsDifferencesInMs) {
    compressedTimestampsContainerPb->add_inner_sections_differences_ms(innerSectionDifferenceInMs);
  }

  for (const auto sectionSize : compressedTimestamps.sectionsSizes) {
    compressedTimestampsContainerPb->add_sections_sizes(sectionSize);
  }
}

void Serializer::serialize(UncompressedTimestampsContainerPb* uncompressedTimestampsContainerPb, const unixTimestamps& unixTimestamps) {
  for (const auto unixTimestamp : unixTimestamps) {
    uncompressedTimestampsContainerPb->add_unix_timestamps_ms(unixTimestamp);
  }
}

void Serializer::serialize(UncompressedTimestampsContainerPb* uncompressedTimestampsContainerPb, const CompressedTimestamps& compressedTimestamps) {
  unixTimestamps unixTimestamps;
  auto uncompressedUnixTimestampInMs = compressedTimestamps.firstUnixTimestampInMs;
  const auto& outerSectionsDifferencesInMs = compressedTimestamps.outerSectionsDifferencesInMs;
  const auto& innerSectionsDifferencesInMs = compressedTimestamps.innerSectionsDifferencesInMs;
  const auto& sectionsSizes = compressedTimestamps.sectionsSizes;

  const auto numberOfSections = sectionsSizes.size();

  for (size_t i = 0; i < numberOfSections; i++) {
    uncompressedUnixTimestampInMs += outerSectionsDifferencesInMs[i];
    const auto numberOfCompressedValues = compressedTimestamps.sectionsSizes[i];
    for (size_t j = 0; j < numberOfCompressedValues; j++) {
      uncompressedTimestampsContainerPb->add_unix_timestamps_ms(uncompressedUnixTimestampInMs + j * innerSectionsDifferencesInMs[i]);
    }
  }
}

void Serializer::serialize(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const unixTimestamps& unixTimestamps) {
  const auto sectionIdxs = Serializer::findSectionIdxs(unixTimestamps);
  const auto numberOfBlocks = sectionIdxs.size();

  /*
   * sectionIdxs.size = 0 -> no timestamps are included
                               return default Values for not set section
   * sectionIdxs.size = 1 -> case 1 : just one section with one timestamps
                               return firstUnixTimestampInMs, outerSectionsDifferencesInMs = {0}, innerSectionsDifferencesInMs = {0}
   *                         case 2 : one section with certain amount of timestamps with same time differences
                               return firstUnixTimestampInMs, outerSectionsDifferencesInMs = {0}, innerSectionsDifferencesInMs with one value
   (BestCase)
   * sectionIdxs.size > 1 -> case 1: normal condition (Last section hold at least 2 timestamps)
                               return calculated compressed Timestamps
   *                         case 2: the last section hold just one timestamp
                               return calculated compressed Timestamps + last innerSectionsDifferencesInMs = {0}
  */
  if (numberOfBlocks == 0) {
    return;
  }

  unixTimestamp firstUnixTimestampInMs = unixTimestamps[0];
  compressedTimestampsContainerPb->set_first_unix_timestamp_ms(firstUnixTimestampInMs);

  if (numberOfBlocks == 1) {
    compressedTimestampsContainerPb->add_inner_sections_differences_ms(unixTimestamps.size() == 1 ? 0 : unixTimestamps[1] - firstUnixTimestampInMs);
    compressedTimestampsContainerPb->add_outer_sections_differences_ms(0);
    compressedTimestampsContainerPb->add_sections_sizes(unixTimestamps.size());
    return;
  }

  compressedTimestampsContainerPb->add_outer_sections_differences_ms(0);
  compressedTimestampsContainerPb->add_inner_sections_differences_ms(unixTimestamps[1] - firstUnixTimestampInMs);
  const auto numberOfDifferences = sectionIdxs.size() - 1;
  for (size_t i = 1; i <= numberOfDifferences; i++) {
    const sectionIdx currentSectionIdx = sectionIdxs[i - 1];
    const sectionIdx nextSectionIdx = sectionIdxs[i];
    compressedTimestampsContainerPb->add_inner_sections_differences_ms(unixTimestamps[currentSectionIdx + 1] - unixTimestamps[currentSectionIdx]);
    compressedTimestampsContainerPb->add_outer_sections_differences_ms(unixTimestamps[nextSectionIdx] - unixTimestamps[currentSectionIdx]);
    compressedTimestampsContainerPb->add_sections_sizes(nextSectionIdx - currentSectionIdx);
  }
  const auto lastBlockIdx = sectionIdxs.back();
  compressedTimestampsContainerPb->add_outer_sections_differences_ms(unixTimestamps[lastBlockIdx] - unixTimestamps[sectionIdxs[numberOfBlocks - 2]]);
  compressedTimestampsContainerPb->add_inner_sections_differences_ms(
      unixTimestamps.size() - 1 == lastBlockIdx ? 0 : unixTimestamps[lastBlockIdx + 1] - unixTimestamps[lastBlockIdx]);
  compressedTimestampsContainerPb->add_sections_sizes(unixTimestamps.size() - lastBlockIdx);
}

sectionIdxs Serializer::findSectionIdxs(const unixTimestamps& unixTimestampsInMs) noexcept {
  sectionIdxs sectionIdxs;
  difference referenceTimeDifferenceInMs = 0;
  bool isNewBlock = true;
  sectionIdxs.push_back(0);
  const auto numberOfElements = unixTimestampsInMs.size();
  for (int i = 1; i < numberOfElements; i++) {  // int i, since protobuf works internally with int
    const auto timeDifferenceInMs = unixTimestampsInMs[i] - unixTimestampsInMs[i - 1];
    if (isNewBlock) {
      referenceTimeDifferenceInMs = timeDifferenceInMs;
      isNewBlock = false;
    }
    if (timeDifferenceInMs != referenceTimeDifferenceInMs) {
      sectionIdxs.push_back(i);
      isNewBlock = true;
    }
  }
  return sectionIdxs;
}

void Serializer::serialize(PhotoplethysmographContainerPb* photoplethysmographContainerPb,
                           const photoplethysmographs& photoplethysmographs,
                           DataForm dataForm) {
  for (const auto& photoplethysmograph : photoplethysmographs) {
    auto* photoplethysmographPb = photoplethysmographContainerPb->add_photoplethysmographs();
    Serializer::serialize(photoplethysmographPb, photoplethysmograph, dataForm);
  }
}

void Serializer::serialize(AccelerometerContainerPb* accelerometerContainerPb, const accelerometers& accelerometers, DataForm dataForm) {
  for (const auto& accelerometer : accelerometers) {
    auto* accelerometerPb = accelerometerContainerPb->add_accelerometers();
    Serializer::serialize(accelerometerPb, accelerometer, dataForm);
  }
}

void Serializer::serialize(PhotoplethysmographPb* photoplethysmographPb, const Photoplethysmograph& photoplethysmograph, DataForm dataForm) {
  if (photoplethysmograph.lightHolds<wavelength>()) {
    photoplethysmographPb->set_wavelength_nm(std::get<wavelength>(*photoplethysmograph.light));
  }

  if (photoplethysmograph.lightHolds<Color>()) {
    photoplethysmographPb->set_color(std::get<Color>(*photoplethysmograph.light));
  }

  if (photoplethysmograph.valuesHolds<uncompressedValues>()) {
    switch (dataForm) {
      case DATA_FORM_UNCOMPRESSED: {
        auto* uncompressedValuesContainerPb = new UncompressedValuesContainerPb();
        Serializer::serialize(uncompressedValuesContainerPb, std::get<uncompressedValues>(*photoplethysmograph.values));
        photoplethysmographPb->set_allocated_uncompressed_values_container(uncompressedValuesContainerPb);
        break;
      }
      case DATA_FORM_COMPRESSED: {
        auto* compressedValuesContainerPb = new CompressedValuesContainerPb();
        Serializer::serializeToCompressedValues(compressedValuesContainerPb, std::get<uncompressedValues>(*photoplethysmograph.values));
        photoplethysmographPb->set_allocated_compressed_values_container(compressedValuesContainerPb);
        break;
      }
    }
  }

  if (photoplethysmograph.valuesHolds<compressedValues>()) {
    switch (dataForm) {
      case DATA_FORM_UNCOMPRESSED: {
        auto* uncompressedValuesContainerPb = new UncompressedValuesContainerPb();
        Serializer::serializeToUncompressedValues(uncompressedValuesContainerPb, std::get<compressedValues>(*photoplethysmograph.values));
        photoplethysmographPb->set_allocated_uncompressed_values_container(uncompressedValuesContainerPb);
        break;
      }
      case DATA_FORM_COMPRESSED: {
        auto* compressedValuesContainerPb = new CompressedValuesContainerPb();
        Serializer::serialize(compressedValuesContainerPb, std::get<compressedValues>(*photoplethysmograph.values));
        photoplethysmographPb->set_allocated_compressed_values_container(compressedValuesContainerPb);
        break;
      }
    }
  }
}

void Serializer::serialize(AccelerometerPb* accelerometerPb, const Accelerometer& accelerometer, DataForm dataForm) {
  if (accelerometer.valuesHolds<uncompressedValues>()) {
    switch (dataForm) {
      case DATA_FORM_UNCOMPRESSED: {
        auto* uncompressedValuesContainerPb = new UncompressedValuesContainerPb();
        Serializer::serialize(uncompressedValuesContainerPb, std::get<uncompressedValues>(*accelerometer.values));
        accelerometerPb->set_allocated_uncompressed_values_container(uncompressedValuesContainerPb);
        break;
      }
      case DATA_FORM_COMPRESSED: {
        auto* compressedValuesContainerPb = new CompressedValuesContainerPb();
        Serializer::serializeToCompressedValues(compressedValuesContainerPb, std::get<uncompressedValues>(*accelerometer.values));
        accelerometerPb->set_allocated_compressed_values_container(compressedValuesContainerPb);
        break;
      }
    }
  }

  if (accelerometer.valuesHolds<compressedValues>()) {
    switch (dataForm) {
      case DATA_FORM_UNCOMPRESSED: {
        auto* uncompressedValuesContainerPb = new UncompressedValuesContainerPb();
        Serializer::serializeToUncompressedValues(uncompressedValuesContainerPb, std::get<compressedValues>(*accelerometer.values));
        accelerometerPb->set_allocated_uncompressed_values_container(uncompressedValuesContainerPb);
        break;
      }
      case DATA_FORM_COMPRESSED: {
        auto* compressedValuesContainerPb = new CompressedValuesContainerPb();
        Serializer::serialize(compressedValuesContainerPb, std::get<compressedValues>(*accelerometer.values));
        accelerometerPb->set_allocated_compressed_values_container(compressedValuesContainerPb);
        break;
      }
    }
  }
}

void Serializer::serialize(UncompressedValuesContainerPb* uncompressedValuesContainerPb, const uncompressedValues& uncompressedValues) {
  for (const auto uncompressedValue : uncompressedValues) {
    uncompressedValuesContainerPb->add_values(uncompressedValue);
  }
}

void Serializer::serialize(CompressedValuesContainerPb* compressedValuesContainerPb, const compressedValues& compressedValues) {
  for (const auto compressedValue : compressedValues) {
    compressedValuesContainerPb->add_values(compressedValue);
  }
}

void Serializer::serializeToCompressedValues(CompressedValuesContainerPb* compressedValuesContainerPb, const uncompressedValues& uncompressedValues) {
  if (uncompressedValues.empty()) {
    return;
  }
  const auto sizeUncompressedValues = uncompressedValues.size();
  auto maxValue = static_cast<compressedValue>(std::numeric_limits<compressedValue>::max());
  if (uncompressedValues[0] <= maxValue) {
    compressedValuesContainerPb->add_values(static_cast<compressedValue>(uncompressedValues[0]));
  } else {
    throw InvalidCastException("Serializer::serializeToCompressedValues", "uncompressedValues[0]");
  }

  for (int i = 1; i < sizeUncompressedValues; i++) {  // int i, since protobuf works internally with int
    const auto difference = static_cast<int64_t>(uncompressedValues[i]) - static_cast<int64_t>(uncompressedValues[i - 1]);
    if (difference <= maxValue) {
      compressedValuesContainerPb->add_values(static_cast<compressedValue>(difference));
    } else {
      throw InvalidCastException("Serializer::serializeToCompressedValues", "difference");
    }
  }
}

void Serializer::serializeToUncompressedValues(UncompressedValuesContainerPb* uncompressedValuesContainerPb,
                                               const compressedValues& compressedValues) {
  uncompressedValue uncompressedValue = 0;
  for (const auto compressedValue : compressedValues) {
    uncompressedValue += compressedValue;
    uncompressedValuesContainerPb->add_values(uncompressedValue);
  }
}
