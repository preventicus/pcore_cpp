/*

Created by Steve Merschel 2025

Copyright © 2025 PREVENTICUS GmbH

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
#include <gmock/gmock.h>

#include "Exceptions.h"
#include "decompressor/DataDecompressor.h"
#include "pcoreConfig.h"
#include "util/utils.h"

using ::testing::ElementsAre;

TEST(DataDecompressorTest, EmptyWithoutDecompressTest) {
  Data data;

  EXPECT_EQ(data.sensors.size(), 0);
  EXPECT_FALSE(data.timestampsHolds<UnixTimestamps>());
  EXPECT_FALSE(data.timestampsHolds<CompressedTimestamps>());
  EXPECT_FALSE(data.metadata.pcoreVersion.has_value());
  EXPECT_EQ(data.metadata.device.id, "");
  EXPECT_EQ(data.metadata.device.name, "");
  EXPECT_EQ(data.metadata.device.manufacturer, "");
  EXPECT_EQ(data.metadata.device.firmwareVersion.major, 0);
  EXPECT_EQ(data.metadata.device.firmwareVersion.minor, 0);
  EXPECT_EQ(data.metadata.device.firmwareVersion.patch, 0);
}

TEST(DataDecompressorTest, EmptyWithDecompressTest) {
  DataPb dataPb; // leer
  Data data;

  DataDecompressor::decompress(data, dataPb);

  EXPECT_EQ(data.sensors.size(), 0);
  EXPECT_FALSE(data.timestampsHolds<UnixTimestamps>());
  EXPECT_FALSE(data.timestampsHolds<CompressedTimestamps>());
  EXPECT_EQ(data.metadata.pcoreVersion->major, 0);
  EXPECT_EQ(data.metadata.pcoreVersion->minor, 0);
  EXPECT_EQ(data.metadata.pcoreVersion->patch, 0);
  EXPECT_EQ(data.metadata.device.id, "");
  EXPECT_EQ(data.metadata.device.name, "");
  EXPECT_EQ(data.metadata.device.manufacturer, "");
  EXPECT_EQ(data.metadata.device.firmwareVersion.major, 0);
  EXPECT_EQ(data.metadata.device.firmwareVersion.minor, 0);
  EXPECT_EQ(data.metadata.device.firmwareVersion.patch, 0);
}

TEST(DataDecompressorTest, MissingUnixTimestampsTest) {
  DataPb dataPb;

  SensorPb* sensorPb = dataPb.add_sensors();
  fillIntValuesPb(sensorPb, {1, 2, 3});
  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, MissingSensorTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {2}, {0}, {3});

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, MismatchedTimestampVectorLengthsTest1) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {2,2}, {0}, {3});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillIntValuesPb(sensorPb, {1, 2, 3});
  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, MismatchedTimestampVectorLengthsTest2) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {2}, {0,2}, {3});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillIntValuesPb(sensorPb, {1,2,3});

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, MismatchedTimestampVectorLengthsTest3) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {2}, {0}, {3,3});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillIntValuesPb(sensorPb, {1,2,3});

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, SensorIntValueCountMismatchTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {2}, {0}, {5});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillIntValuesPb(sensorPb, {3,2});

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, SensorDoubleValueCountMismatchTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {2}, {0}, {5});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillDoubleValuesPb(sensorPb, {3.1,2.2});

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, OuterSectionDurationFirstValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {0}, {10}, {1});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillDoubleValuesPb(sensorPb, {3.1});

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, OuterSectionDurationValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {2,2}, {0,0}, {1,1});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillDoubleValuesPb(sensorPb, {3.1,2.2});

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, InnerSectionDurationFirstValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {0,2}, {0,1}, {1,1});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillDoubleValuesPb(sensorPb, {3.1,2.2});

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, InnerSectionDurationValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {2,0}, {0,1}, {1,1});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillDoubleValuesPb(sensorPb, {3.1,2.2});

  Data data;
  EXPECT_NO_THROW(DataDecompressor::decompress(data, dataPb));
}

TEST(DataDecompressorTest, InnerSectionDurationValueTest2) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {2}, {0}, {1});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillDoubleValuesPb(sensorPb, {3.1});
  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, sectionsSizesValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(timestamps, 1, {2,2}, {0,2}, {2,0});

  SensorPb* sensorPb = dataPb.add_sensors();
  fillDoubleValuesPb(sensorPb, {3.1,2.2});

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, CompletTest) {

  DataPb dataPb;

  const auto metadataPb = dataPb.mutable_metadata();
  metadataPb->set_timezone_offset_min(310);
  const auto pcoreVersion = metadataPb->mutable_pcore_version();
  pcoreVersion->set_major(PCORE_VERSION_MAJOR);
  pcoreVersion->set_minor(PCORE_VERSION_MINOR);
  pcoreVersion->set_patch(PCORE_VERSION_PATCH);

  const auto devicePb = metadataPb->mutable_device();
  devicePb->set_id("I3212JH");
  devicePb->set_name("Name");
  devicePb->set_manufacturer("Xw2");
  const auto versionPb = devicePb->mutable_firmware_version();
  versionPb->set_major(3);
  versionPb->set_minor(2);
  versionPb->set_patch(1);

  const auto compressedTimestampContainer = dataPb.mutable_compressed_timestamps_container();
  fillCompressedTimestampsContainerPb(compressedTimestampContainer, 1, {1}, {0}, {5});

  const auto sensorPpgRedPb = dataPb.add_sensors();
  const auto photoplethysmographRedPb = sensorPpgRedPb->mutable_photoplethysmograph();
  photoplethysmographRedPb->set_color(Color::Data_Sensor_Photoplethysmograph_Color_COLOR_RED);
  fillIntValuesPb(sensorPpgRedPb, {0, 3, -2, 2, -1});

  const auto sensorPpgGreenPb = dataPb.add_sensors();
  const auto photoplethysmographGreenPb = sensorPpgGreenPb->mutable_photoplethysmograph();
  photoplethysmographGreenPb->set_color(Color::Data_Sensor_Photoplethysmograph_Color_COLOR_GREEN);
  fillIntValuesPb(sensorPpgGreenPb, {3, 2, -3, -1, 3});

  const auto sensorPpgBluePb = dataPb.add_sensors();
  const auto photoplethysmographBluePb = sensorPpgBluePb->mutable_photoplethysmograph();
  photoplethysmographBluePb->set_color(Color::Data_Sensor_Photoplethysmograph_Color_COLOR_BLUE);
  fillIntValuesPb(sensorPpgBluePb, {0, 0, 0, 0, 0});

  const auto sensorPpg400Pb = dataPb.add_sensors();
  const auto photoplethysmograph400Pb = sensorPpg400Pb->mutable_photoplethysmograph();
  photoplethysmograph400Pb->set_wavelength_nm(400);
  fillIntValuesPb(sensorPpg400Pb, {4, 2, -3, -1, 2});

  const auto sensorAccXPb = dataPb.add_sensors();
  const auto accelerometerXPb = sensorAccXPb->mutable_accelerometer();
  accelerometerXPb->set_type(com::preventicus::pcore::Data_Sensor_Accelerometer_Type_TYPE_X_COORDINATE);
  fillIntValuesPb(sensorAccXPb, {0, 0, 0, -200, 200});

  const auto sensorAccYPb = dataPb.add_sensors();
  const auto accelerometerYPb = sensorAccYPb->mutable_accelerometer();
  accelerometerYPb->set_type(com::preventicus::pcore::Data_Sensor_Accelerometer_Type_TYPE_Y_COORDINATE);
  fillIntValuesPb(sensorAccYPb, {0, 0, 0, 200, -200});

  const auto sensorAccZPb = dataPb.add_sensors();
  const auto accelerometerZPb = sensorAccZPb->mutable_accelerometer();
  accelerometerZPb->set_type(com::preventicus::pcore::Data_Sensor_Accelerometer_Type_TYPE_Z_COORDINATE);
  fillIntValuesPb(sensorAccZPb, {0, 100, -100, -200, 200});

  const auto sensorAccNormPb = dataPb.add_sensors();
  const auto accelerometerNormPb = sensorAccNormPb->mutable_accelerometer();
  accelerometerNormPb->set_type(com::preventicus::pcore::Data_Sensor_Accelerometer_Type_TYPE_EUCLIDEAN_DIFFERENCES_NORM);
  fillDoubleValuesPb(sensorAccNormPb, {3.21274389, 8.723849, 400.782934, 43.839240, 64.34894});

  Data data;
  DataDecompressor::decompress(data, dataPb);

  EXPECT_EQ(dataPb.metadata().device().name(), data.metadata.device.name);
  EXPECT_EQ(dataPb.metadata().device().manufacturer(), data.metadata.device.manufacturer);
  EXPECT_EQ(dataPb.metadata().device().id(), data.metadata.device.id);
  EXPECT_EQ(dataPb.metadata().device().firmware_version().major(), data.metadata.device.firmwareVersion.major);
  EXPECT_EQ(dataPb.metadata().device().firmware_version().minor(), data.metadata.device.firmwareVersion.minor);
  EXPECT_EQ(dataPb.metadata().device().firmware_version().patch(), data.metadata.device.firmwareVersion.patch);

  EXPECT_EQ(data.metadata.pcoreVersion->major, PCORE_VERSION_MAJOR);
  EXPECT_EQ(data.metadata.pcoreVersion->minor, PCORE_VERSION_MINOR);
  EXPECT_EQ(data.metadata.pcoreVersion->patch, PCORE_VERSION_PATCH);

  EXPECT_EQ(data.metadata.timezoneOffsetInMin, dataPb.metadata().timezone_offset_min());

  EXPECT_THAT(std::get<UnixTimestamps>(*data.timestamps), ElementsAre(1,2,3,4,5));

  EXPECT_EQ(data.sensors.size(), 8);

  EXPECT_TRUE(data.sensors[0].typeHolds<Photoplethysmograph>());
  EXPECT_TRUE(std::get<Photoplethysmograph>(*data.sensors[0].type).lightHolds<Color>());
  EXPECT_EQ(std::get<Color>(*std::get<Photoplethysmograph>(*data.sensors[0].type).light), Color::Data_Sensor_Photoplethysmograph_Color_COLOR_RED);
  EXPECT_THAT(std::get<IntValues>(*data.sensors[0].values), ElementsAre(0,3,1,3,2));

  EXPECT_TRUE(data.sensors[1].typeHolds<Photoplethysmograph>());
  EXPECT_TRUE(std::get<Photoplethysmograph>(*data.sensors[1].type).lightHolds<Color>());
  EXPECT_EQ(std::get<Color>(*std::get<Photoplethysmograph>(*data.sensors[1].type).light), Color::Data_Sensor_Photoplethysmograph_Color_COLOR_GREEN);
  EXPECT_THAT(std::get<IntValues>(*data.sensors[1].values), ElementsAre(3,5,2,1,4));

  EXPECT_TRUE(data.sensors[2].typeHolds<Photoplethysmograph>());
  EXPECT_TRUE(std::get<Photoplethysmograph>(*data.sensors[2].type).lightHolds<Color>());
  EXPECT_EQ(std::get<Color>(*std::get<Photoplethysmograph>(*data.sensors[2].type).light), Color::Data_Sensor_Photoplethysmograph_Color_COLOR_BLUE);
  EXPECT_THAT(std::get<IntValues>(*data.sensors[2].values), ElementsAre(0,0,0,0,0));

  EXPECT_TRUE(data.sensors[3].typeHolds<Photoplethysmograph>());
  EXPECT_TRUE(std::get<Photoplethysmograph>(*data.sensors[3].type).lightHolds<Wavelength>());
  EXPECT_EQ(std::get<Wavelength>(*std::get<Photoplethysmograph>(*data.sensors[3].type).light), 400);
  EXPECT_THAT(std::get<IntValues>(*data.sensors[3].values), ElementsAre(4,6,3,2,4));

  EXPECT_TRUE(data.sensors[4].typeHolds<Accelerometer>());
  EXPECT_EQ(std::get<Accelerometer>(*data.sensors[4].type).type, AccelerometerPb::TYPE_X_COORDINATE);
  EXPECT_THAT(std::get<IntValues>(*data.sensors[4].values), ElementsAre(0,0,0,-200,0));

  EXPECT_TRUE(data.sensors[5].typeHolds<Accelerometer>());
  EXPECT_EQ(std::get<Accelerometer>(*data.sensors[5].type).type, AccelerometerPb::TYPE_Y_COORDINATE);
  EXPECT_THAT(std::get<IntValues>(*data.sensors[5].values), ElementsAre(0,0,0,200,0));

  EXPECT_TRUE(data.sensors[6].typeHolds<Accelerometer>());
  EXPECT_EQ(std::get<Accelerometer>(*data.sensors[6].type).type, AccelerometerPb::TYPE_Z_COORDINATE);
  EXPECT_THAT(std::get<IntValues>(*data.sensors[6].values), ElementsAre(0,100,0,-200,0));

  EXPECT_TRUE(data.sensors[7].typeHolds<Accelerometer>());
  EXPECT_EQ(std::get<Accelerometer>(*data.sensors[7].type).type, AccelerometerPb::TYPE_EUCLIDEAN_DIFFERENCES_NORM);
  EXPECT_THAT(std::get<DoubleValues>(*data.sensors[7].values), ElementsAre(3.21274389,8.723849,400.782934,43.839240,64.34894));
}