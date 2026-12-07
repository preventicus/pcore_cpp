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

#include <gtest/gtest.h>
#include "PcoreVersion.h"
#include "builder/DataBuilder.h"
#include "builder/MetadataBuilder.h"
#include "builder/SensorBuilder.h"

using namespace PCore;

TEST(SensorBuilderTest, DefaultChannelTest) {
  const auto sensor = SensorBuilder().withIntValues({1, 2}).withPhotoplethysmographWavelength(530).build();
  ASSERT_TRUE(sensor.typeHolds<Photoplethysmograph>());
  const auto& photoplethysmograph = std::get<Photoplethysmograph>(*sensor.type);
  EXPECT_EQ(std::get<Wavelength>(*photoplethysmograph.light), 530u);
  EXPECT_EQ(photoplethysmograph.channel, 0u);
  EXPECT_EQ(std::get<IntValues>(*sensor.values), (IntValues{1, 2}));
}

TEST(SensorBuilderTest, LastValuesAndTypeWinTest) {
  const auto sensor = SensorBuilder()
                          .withIntValues({1})
                          .withDoubleValues({0.5})
                          .withPhotoplethysmographColor(PhotoplethysmographPb::COLOR_GREEN, 3)
                          .withAccelerometerType(AccelerometerPb::TYPE_X_COORDINATE, 2)
                          .build();
  EXPECT_TRUE(sensor.valuesHolds<DoubleValues>());
  ASSERT_TRUE(sensor.typeHolds<Accelerometer>());
  EXPECT_EQ(std::get<Accelerometer>(*sensor.type), (Accelerometer{AccelerometerPb::TYPE_X_COORDINATE, 2}));
}

TEST(MetadataBuilderTest, WithoutDeviceTest) {
  const auto metadata = MetadataBuilder().withTimezoneOffset(60).build();
  EXPECT_EQ(metadata.timezoneOffsetInMin, 60);
  EXPECT_EQ(metadata.pcoreVersion, PcoreVersion::asVersion());
  EXPECT_EQ(metadata.minReaderVersion, PcoreMinReaderVersion::asVersion());
  EXPECT_FALSE(metadata.device.has_value());
}

TEST(MetadataBuilderTest, WithDeviceTest) {
  const auto metadata = MetadataBuilder().withDeviceName("name").withDeviceId("id").withDeviceManufacturer("manufacturer").build();
  ASSERT_TRUE(metadata.device.has_value());
  EXPECT_EQ(metadata.device->name, "name");
  EXPECT_EQ(metadata.device->id, "id");
  EXPECT_EQ(metadata.device->manufacturer, "manufacturer");
  // a device always has a firmware version, 0.0.0 if none was given
  EXPECT_EQ(metadata.device->firmwareVersion, (Version{0, 0, 0}));
}

TEST(MetadataBuilderTest, WithFirmwareVersionTest) {
  const auto metadata = MetadataBuilder().withDeviceFirmwareVersion(1, 2, 3).build();
  ASSERT_TRUE(metadata.device.has_value());
  EXPECT_EQ(metadata.device->firmwareVersion, (Version{1, 2, 3}));
}

TEST(DataBuilderTest, EmptyTest) {
  const auto data = DataBuilder().build();
  EXPECT_FALSE(data.metadata.has_value());
  EXPECT_TRUE(data.timestamps.empty());
  EXPECT_TRUE(data.sensors.empty());
}

TEST(DataBuilderTest, SensorsTest) {
  const auto ecg1 = SensorBuilder().withElectrocardiogramChannel(1).build();
  const auto ecg2 = SensorBuilder().withElectrocardiogramChannel(2).build();
  const auto data = DataBuilder().withSensor(ecg1).withSensors({ecg2}).withSensor(ecg1).withTimestamps({1, 2}).build();
  EXPECT_TRUE(data.sensors == (Sensors{ecg2, ecg1}));
  EXPECT_EQ(data.timestamps, (UnixTimestamps{1, 2}));
}

TEST(DataBuilderTest, BuildReturnsCopyTest) {
  DataBuilder builder;
  builder.withTimestamps({1});
  const auto first = builder.build();
  builder.withTimestamps({2}).withMetadata(Metadata{});
  EXPECT_EQ(first.timestamps, (UnixTimestamps{1}));
  EXPECT_FALSE(first.metadata.has_value());
}

TEST(DataBuilderTest, BuildTwiceAndOnTemporaryTest) {
  // A builder that is kept can build several times, each result a copy. A temporary builder, as in the usual chain, moves
  // its values into the result instead of copying them; the result is the same.
  const IntValues values = {5, 7, 9};
  const UnixTimestamps timestamps = {1000, 1010, 1020};
  SensorBuilder sensorBuilder;
  sensorBuilder.withIntValues(values).withElectrocardiogramChannel(1);
  const auto firstSensor = sensorBuilder.build();
  const auto secondSensor = sensorBuilder.build();
  EXPECT_EQ(firstSensor, secondSensor);
  EXPECT_EQ(SensorBuilder().withIntValues(values).withElectrocardiogramChannel(1).build(), firstSensor);

  DataBuilder dataBuilder;
  dataBuilder.withTimestamps(timestamps).withSensor(firstSensor);
  const auto data = DataBuilder().withTimestamps(timestamps).withSensor(SensorBuilder().withIntValues(values).withElectrocardiogramChannel(1).build()).build();
  EXPECT_EQ(dataBuilder.build(), data);
  EXPECT_EQ(dataBuilder.build(), data);
  // the inputs are unchanged
  EXPECT_EQ(values, (IntValues{5, 7, 9}));
  EXPECT_EQ(timestamps, (UnixTimestamps{1000, 1010, 1020}));
}
