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

#include "helpers/TestData.h"
#include "builder/DataBuilder.h"
#include "builder/MetadataBuilder.h"
#include "builder/SensorBuilder.h"
#include "compressor/DataCompressor.h"

using namespace PCore;

namespace TestData {
  Data buildNormalData() {
    const auto metadata = MetadataBuilder().withTimezoneOffset(400).withDeviceFirmwareVersion(3, 2, 1).withDeviceManufacturer("ABC").withDeviceName("xyz").withDeviceId("123").build();
    const auto sensorEcg = SensorBuilder().withIntValues({1, 2, 3}).withElectrocardiogramChannel(1).build();
    const auto sensorPpgBlue = SensorBuilder().withIntValues({1, 2, 3}).withPhotoplethysmographColor(Color::Data_Sensor_Photoplethysmograph_Color_COLOR_BLUE, 1).build();
    const auto sensorPpg700 = SensorBuilder().withDoubleValues({1.0, 2.0, 3.0}).withPhotoplethysmographWavelength(700).build();
    const auto sensorAcc = SensorBuilder().withIntValues({1, 2, 3}).withAccelerometerType(AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_Z_COORDINATE, 2).build();
    return DataBuilder().withMetadata(metadata).withSensor(sensorEcg).withSensor(sensorPpgBlue).withSensor(sensorPpg700).withSensor(sensorAcc).withTimestamps({10, 20, 30}).build();
  }

  DataPb buildDataPb(const uint64_t firstUnixTimestampMs,
                     const std::vector<uint32_t>& sectionsSizes,
                     const std::vector<uint32_t>& innerSectionsDurationsMs,
                     const std::vector<uint32_t>& outerSectionsDurationsMs,
                     const std::vector<int64_t>& compressedIntValues) {
    DataPb dataPb;
    auto* container = dataPb.mutable_compressed_timestamps_container();
    container->set_first_unix_timestamp_ms(firstUnixTimestampMs);
    container->mutable_sections_sizes()->Add(sectionsSizes.begin(), sectionsSizes.end());
    container->mutable_inner_sections_durations_ms()->Add(innerSectionsDurationsMs.begin(), innerSectionsDurationsMs.end());
    container->mutable_outer_sections_durations_ms()->Add(outerSectionsDurationsMs.begin(), outerSectionsDurationsMs.end());
    auto* sensorPb = dataPb.add_sensors();
    sensorPb->mutable_electrocardiogram()->set_channel(1);
    sensorPb->mutable_int_values_container()->mutable_values()->Add(compressedIntValues.begin(), compressedIntValues.end());
    return dataPb;
  }

  DataPb compressedEcgData() {
    const auto sensor = SensorBuilder().withIntValues({1, 2, 3}).withElectrocardiogramChannel(1).build();
    return DataCompressor::compress(DataBuilder().withSensor(sensor).withTimestamps({10, 20, 30}).build());
  }
}  // namespace TestData
