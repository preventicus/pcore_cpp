//
// Created by Steve Merschel on 30.04.25.
//

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "Exceptions.h"
#include "decompressor/DataDecompressor.h"
#include "pcoreConfig.h"

using ::testing::ElementsAre;

TEST(DataDecompressorTest, EmptyWithoutDecompressTest) {
  Data data;

  EXPECT_EQ(data.sensors.size(), 0);
  EXPECT_FALSE(data.timestampsHolds<UnixTimestamps>());
  EXPECT_FALSE(data.timestampsHolds<CompressedTimestamps>());
  EXPECT_FALSE(data.metadata.version.has_value());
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
  EXPECT_EQ(data.metadata.version->major, 0);
  EXPECT_EQ(data.metadata.version->minor, 0);
  EXPECT_EQ(data.metadata.version->patch, 0);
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
  sensorPb->mutable_int_values_container()->add_values(1);
  sensorPb->mutable_int_values_container()->add_values(2);
  sensorPb->mutable_int_values_container()->add_values(3);

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, MissingSensorTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(3);
  timestamps->set_first_unix_timestamp_ms(1);

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, MismatchedTimestampVectorLengthsTest1) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(3);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_int_values_container()->add_values(1);
  sensorPb->mutable_int_values_container()->add_values(2);
  sensorPb->mutable_int_values_container()->add_values(3);

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, MismatchedTimestampVectorLengthsTest2) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(3);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_int_values_container()->add_values(1);
  sensorPb->mutable_int_values_container()->add_values(2);
  sensorPb->mutable_int_values_container()->add_values(3);

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, MismatchedTimestampVectorLengthsTest3) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(3);
  timestamps->add_sections_sizes(3);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_int_values_container()->add_values(1);
  sensorPb->mutable_int_values_container()->add_values(2);
  sensorPb->mutable_int_values_container()->add_values(3);

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, SensorIntValueCountMismatchTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(5);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_int_values_container()->add_values(3);
  sensorPb->mutable_int_values_container()->add_values(2);

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, SensorDoubleValueCountMismatchTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(5);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);
  sensorPb->mutable_double_values_container()->add_values(2.2);

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, OuterSectionDurationFirstValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(10);
  timestamps->add_inner_sections_durations_ms(0);
  timestamps->add_sections_sizes(1);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, OuterSectionDurationValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(1);
  timestamps->add_sections_sizes(1);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);
  sensorPb->mutable_double_values_container()->add_values(2.2);
  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, InnerSectionDurationFirstValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(1);
  timestamps->add_inner_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(1);
  timestamps->add_sections_sizes(1);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);
  sensorPb->mutable_double_values_container()->add_values(2.2);

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, InnerSectionDurationValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(1);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(0);
  timestamps->add_sections_sizes(1);
  timestamps->add_sections_sizes(1);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);
  sensorPb->mutable_double_values_container()->add_values(2.2);

  Data data;
  EXPECT_NO_THROW(DataDecompressor::decompress(data, dataPb));
}

TEST(DataDecompressorTest, InnerSectionDurationValueTest2) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(1);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);

  Data data;
  EXPECT_THROW(DataDecompressor::decompress(data, dataPb), InvalidDataException);
}

TEST(DataDecompressorTest, sectionsSizesValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(2);
  timestamps->add_sections_sizes(0);
  timestamps->set_first_unix_timestamp_ms(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);
  sensorPb->mutable_double_values_container()->add_values(2.2);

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
  compressedTimestampContainer->set_first_unix_timestamp_ms(1);
  compressedTimestampContainer->add_inner_sections_durations_ms(1);
  compressedTimestampContainer->add_outer_sections_durations_ms(0);
  compressedTimestampContainer->add_sections_sizes(5);

  const auto sensorPpgRedPb = dataPb.add_sensors();
  const auto photoplethysmographRedPb = sensorPpgRedPb->mutable_photoplethysmograph();
  photoplethysmographRedPb->set_color(Color::Data_Sensor_Photoplethysmograph_Color_COLOR_RED);
  auto intValuesContainer = sensorPpgRedPb->mutable_int_values_container();
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(3);
  intValuesContainer->add_values(-2);
  intValuesContainer->add_values(2);
  intValuesContainer->add_values(-1);

  const auto sensorPpgGreenPb = dataPb.add_sensors();
  const auto photoplethysmographGreenPb = sensorPpgGreenPb->mutable_photoplethysmograph();
  photoplethysmographGreenPb->set_color(Color::Data_Sensor_Photoplethysmograph_Color_COLOR_GREEN);
  intValuesContainer = sensorPpgGreenPb->mutable_int_values_container();
  intValuesContainer->add_values(3);
  intValuesContainer->add_values(2);
  intValuesContainer->add_values(-3);
  intValuesContainer->add_values(-1);
  intValuesContainer->add_values(3);

  const auto sensorPpgBluePb = dataPb.add_sensors();
  const auto photoplethysmographBluePb = sensorPpgBluePb->mutable_photoplethysmograph();
  photoplethysmographBluePb->set_color(Color::Data_Sensor_Photoplethysmograph_Color_COLOR_BLUE);
  intValuesContainer = sensorPpgBluePb->mutable_int_values_container();
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(0);

  const auto sensorPpg400Pb = dataPb.add_sensors();
  const auto photoplethysmograph400Pb = sensorPpg400Pb->mutable_photoplethysmograph();
  photoplethysmograph400Pb->set_wavelength_nm(400);
  intValuesContainer = sensorPpg400Pb->mutable_int_values_container();
  intValuesContainer->add_values(4);
  intValuesContainer->add_values(2);
  intValuesContainer->add_values(-3);
  intValuesContainer->add_values(-1);
  intValuesContainer->add_values(2);

  const auto sensorAccXPb = dataPb.add_sensors();
  const auto accelerometerXPb = sensorAccXPb->mutable_accelerometer();
  accelerometerXPb->set_type(com::preventicus::pcore::Data_Sensor_Accelerometer_Type_TYPE_X_COORDINATE);
  intValuesContainer = sensorAccXPb->mutable_int_values_container();
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(-200);
  intValuesContainer->add_values(200);

  const auto sensorAccYPb = dataPb.add_sensors();
  const auto accelerometerYPb = sensorAccYPb->mutable_accelerometer();
  accelerometerYPb->set_type(com::preventicus::pcore::Data_Sensor_Accelerometer_Type_TYPE_Y_COORDINATE);
  intValuesContainer = sensorAccYPb->mutable_int_values_container();
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(200);
  intValuesContainer->add_values(-200);

  const auto sensorAccZPb = dataPb.add_sensors();
  const auto accelerometerZPb = sensorAccZPb->mutable_accelerometer();
  accelerometerZPb->set_type(com::preventicus::pcore::Data_Sensor_Accelerometer_Type_TYPE_Z_COORDINATE);
  intValuesContainer = sensorAccZPb->mutable_int_values_container();
  intValuesContainer->add_values(0);
  intValuesContainer->add_values(100);
  intValuesContainer->add_values(-100);
  intValuesContainer->add_values(-200);
  intValuesContainer->add_values(200);

  const auto sensorAccNormPb = dataPb.add_sensors();
  const auto accelerometerNormPb = sensorAccNormPb->mutable_accelerometer();
  accelerometerNormPb->set_type(com::preventicus::pcore::Data_Sensor_Accelerometer_Type_TYPE_EUCLIDEAN_DIFFERENCES_NORM);
  const auto doubleValuesContainer = sensorAccNormPb->mutable_double_values_container();
  doubleValuesContainer->add_values(3.21274389);
  doubleValuesContainer->add_values(8.723849);
  doubleValuesContainer->add_values(400.782934);
  doubleValuesContainer->add_values(43.839240);
  doubleValuesContainer->add_values(64.34894);

  Data data;
  DataDecompressor::decompress(data, dataPb);

  EXPECT_EQ(dataPb.metadata().device().name(), data.metadata.device.name);
  EXPECT_EQ(dataPb.metadata().device().manufacturer(), data.metadata.device.manufacturer);
  EXPECT_EQ(dataPb.metadata().device().id(), data.metadata.device.id);
  EXPECT_EQ(dataPb.metadata().device().firmware_version().major(), data.metadata.device.firmwareVersion.major);
  EXPECT_EQ(dataPb.metadata().device().firmware_version().minor(), data.metadata.device.firmwareVersion.minor);
  EXPECT_EQ(dataPb.metadata().device().firmware_version().patch(), data.metadata.device.firmwareVersion.patch);

  EXPECT_EQ(data.metadata.version->major, PCORE_VERSION_MAJOR);
  EXPECT_EQ(data.metadata.version->minor, PCORE_VERSION_MINOR);
  EXPECT_EQ(data.metadata.version->patch, PCORE_VERSION_PATCH);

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