//
// Created by Steve Merschel on 30.04.25.
//

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "deserializers/DataDeserializer.h"
#include "Exceptions.h"
using ::testing::ElementsAre;

TEST(DataDeserializerTest, EmptyWithoutDeserializeTest) {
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

TEST(DataDeserializerTest, EmptyWithDeserializeTest) {
  DataPb dataPb; // leer
  Data data;

  DataDeserializer::deserialize(data, dataPb);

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

TEST(DataDeserializerTest, MissingUnixTimestampsTest) {
  DataPb dataPb;

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_int_values_container()->add_values(1);
  sensorPb->mutable_int_values_container()->add_values(2);
  sensorPb->mutable_int_values_container()->add_values(3);

  Data data;
  EXPECT_THROW(DataDeserializer::deserialize(data, dataPb), InvalidDataException);
}

TEST(DataDeserializerTest, MissingSensorTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(10);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(3);

  Data data;
  EXPECT_THROW(DataDeserializer::deserialize(data, dataPb), InvalidDataException);
}

TEST(DataDeserializerTest, MismatchedTimestampVectorLengthsTest1) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(3);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_int_values_container()->add_values(1);
  sensorPb->mutable_int_values_container()->add_values(2);
  sensorPb->mutable_int_values_container()->add_values(3);

  Data data;
  EXPECT_THROW(DataDeserializer::deserialize(data, dataPb), InvalidDataException);
}

TEST(DataDeserializerTest, MismatchedTimestampVectorLengthsTest2) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(3);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_int_values_container()->add_values(1);
  sensorPb->mutable_int_values_container()->add_values(2);
  sensorPb->mutable_int_values_container()->add_values(3);

  Data data;
  EXPECT_THROW(DataDeserializer::deserialize(data, dataPb), InvalidDataException);
}

TEST(DataDeserializerTest, MismatchedTimestampVectorLengthsTest3) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(3);
  timestamps->add_sections_sizes(3);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_int_values_container()->add_values(1);
  sensorPb->mutable_int_values_container()->add_values(2);
  sensorPb->mutable_int_values_container()->add_values(3);

  Data data;
  EXPECT_THROW(DataDeserializer::deserialize(data, dataPb), InvalidDataException);
}

TEST(DataDeserializerTest, SensorValueCountMismatchTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(10);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(5);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);
  sensorPb->mutable_double_values_container()->add_values(2.2);

  Data data;
  EXPECT_THROW(DataDeserializer::deserialize(data, dataPb), InvalidDataException);
}

TEST(DataDeserializerTest, OuterSectionDurationFirstValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(10);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);

  Data data;
  EXPECT_THROW(DataDeserializer::deserialize(data, dataPb), InvalidDataException);
}

TEST(DataDeserializerTest, OuterSectionDurationFirstValueTest2) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(1);
  timestamps->add_sections_sizes(1);
  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);
  sensorPb->mutable_double_values_container()->add_values(3.1);
  Data data;
  EXPECT_THROW(DataDeserializer::deserialize(data, dataPb), InvalidDataException);
}

TEST(DataDeserializerTest, InnerSectionDurationFirstValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(1);
  timestamps->add_inner_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(1);
  timestamps->add_sections_sizes(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);
  sensorPb->mutable_double_values_container()->add_values(3.1);

  Data data;
  EXPECT_THROW(DataDeserializer::deserialize(data, dataPb), InvalidDataException);
}

TEST(DataDeserializerTest, InnerSectionDurationFirstValueTest2) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(1);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(0);
  timestamps->add_sections_sizes(1);
  timestamps->add_sections_sizes(1);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);
  sensorPb->mutable_double_values_container()->add_values(3.1);

  Data data;
  EXPECT_NO_THROW(DataDeserializer::deserialize(data, dataPb));
}

TEST(DataDeserializerTest, sectionsSizesValueTest) {
  DataPb dataPb;

  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_inner_sections_durations_ms(2);
  timestamps->add_sections_sizes(2);
  timestamps->add_sections_sizes(0);

  SensorPb* sensorPb = dataPb.add_sensors();
  sensorPb->mutable_double_values_container()->add_values(3.1);
  sensorPb->mutable_double_values_container()->add_values(3.1);

  Data data;
  EXPECT_THROW(DataDeserializer::deserialize(data, dataPb), InvalidDataException);
}

//
//TEST(DataDeserializerTest, CompletTest) {
//
//  Data data;
//
//  Version version = {3,2,1};
//
//  Device device;
//  device.firmwareVersion = version;
//  device.id = "I3212JH";
//  device.name = "Name";
//  device.manufacturer = "Xw2";
//
//  Metadata metadata;
//  metadata.device = device;
//  metadata.timezoneOffsetInMin = 310;
//
//  data.metadata = metadata;
//  data.timestamps = UnixTimestamps{1,2, 3, 4, 5};
//
//  Photoplethysmograph photoplethysmographRed;
//  photoplethysmographRed.light = Color::Data_Sensor_Photoplethysmograph_Color_COLOR_RED;
//
//  Sensor sensorPpgRed;
//  sensorPpgRed.type = photoplethysmographRed;
//  sensorPpgRed.values = IntValues{0,3,1,3,2};
//
//  data.sensors.push_back(sensorPpgRed);
//
//  Photoplethysmograph photoplethysmographGreen;
//  photoplethysmographGreen.light = Color::Data_Sensor_Photoplethysmograph_Color_COLOR_GREEN;
//
//  Sensor sensorPpgGreen;
//  sensorPpgGreen.type = photoplethysmographGreen;
//  sensorPpgGreen.values = IntValues{3,5,2,1,4};
//
//  data.sensors.push_back(sensorPpgGreen);
//
//  Photoplethysmograph photoplethysmographBlue;
//  photoplethysmographBlue.light = Color::Data_Sensor_Photoplethysmograph_Color_COLOR_BLUE;
//
//  Sensor sensorPpgBlue;
//  sensorPpgBlue.type = photoplethysmographBlue;
//  sensorPpgBlue.values = IntValues{0,0,0,0,0};
//
//  data.sensors.push_back(sensorPpgBlue);
//
//  Photoplethysmograph photoplethysmograph400;
//  photoplethysmograph400.light = Wavelength{400};
//
//  Sensor sensorPpg400;
//  sensorPpg400.type = photoplethysmograph400;
//  sensorPpg400.values = IntValues{4,6,3,2,4};
//
//  data.sensors.push_back(sensorPpg400);
//
//  // todo testen mit fehlermeldung, dass values und timestamp gleich lang sind.
//
//  Accelerometer accelerometerX;
//  accelerometerX.type = AccelerometerPb::TYPE_X_COORDINATE;
//
//  Sensor sensorAccX;
//  sensorAccX.type = accelerometerX;
//  sensorAccX.values = IntValues{0,0,0,-200,0};
//
//  data.sensors.push_back(sensorAccX);
//
//  Accelerometer accelerometerY;
//  accelerometerY.type = AccelerometerPb::TYPE_Y_COORDINATE;
//
//  Sensor sensorAccY;
//  sensorAccY.type = accelerometerY;
//  sensorAccY.values = IntValues{0,0,0,200,0};
//
//  data.sensors.push_back(sensorAccY);
//
//  Accelerometer accelerometerZ;
//  accelerometerZ.type = AccelerometerPb::TYPE_Z_COORDINATE;
//
//  Sensor sensorAccZ;
//  sensorAccZ.type = accelerometerZ;
//  sensorAccZ.values = IntValues{0,100,0,-200,0};
//
//  data.sensors.push_back(sensorAccZ);
//
//  Accelerometer accelerometerNorm;
//  accelerometerNorm.type = AccelerometerPb::TYPE_EUCLIDEAN_DIFFERENCES_NORM;
//
//  Sensor sensorAccNorm;
//  sensorAccNorm.type = accelerometerNorm;
//  sensorAccNorm.values = DoubleValues{3.21274389,8.723849,400.782934,43.839240,64.34894};
//
//  data.sensors.push_back(sensorAccNorm);
//
//  DataPb dataPb;
//  DataSerializer::serialize(&dataPb, data);
//
//  EXPECT_TRUE(dataPb.has_metadata());
//
//  EXPECT_TRUE(dataPb.metadata().has_device());
//  EXPECT_EQ(dataPb.metadata().device().name(), data.metadata.device.name);
//  EXPECT_EQ(dataPb.metadata().device().manufacturer(), data.metadata.device.manufacturer);
//  EXPECT_EQ(dataPb.metadata().device().id(), data.metadata.device.id);
//  EXPECT_TRUE(dataPb.metadata().device().has_firmware_version());
//  EXPECT_EQ(dataPb.metadata().device().firmware_version().major(), data.metadata.device.firmwareVersion.major);
//  EXPECT_EQ(dataPb.metadata().device().firmware_version().minor(), data.metadata.device.firmwareVersion.minor);
//  EXPECT_EQ(dataPb.metadata().device().firmware_version().patch(), data.metadata.device.firmwareVersion.patch);
//
//  EXPECT_TRUE(dataPb.metadata().has_pcore_version());
//  EXPECT_EQ(dataPb.metadata().pcore_version().major(), PCORE_VERSION_MAJOR);
//  EXPECT_EQ(dataPb.metadata().pcore_version().minor(), PCORE_VERSION_MINOR);
//  EXPECT_EQ(dataPb.metadata().pcore_version().patch(), PCORE_VERSION_PATCH);
//
//  EXPECT_EQ(dataPb.metadata().timezone_offset_min(), data.metadata.timezoneOffsetInMin);
//
//  EXPECT_EQ(dataPb.compressed_timestamps_container().first_unix_timestamp_ms(), std::get<UnixTimestamps>(*data.timestamps)[0]);
//  EXPECT_EQ(dataPb.compressed_timestamps_container().inner_sections_durations_ms().size(), 1);
//  EXPECT_THAT(dataPb.compressed_timestamps_container().inner_sections_durations_ms(), ElementsAre(1));
//  EXPECT_EQ(dataPb.compressed_timestamps_container().outer_sections_durations_ms().size(), 1);
//  EXPECT_THAT(dataPb.compressed_timestamps_container().outer_sections_durations_ms(), ElementsAre(0));
//  EXPECT_EQ(dataPb.compressed_timestamps_container().sections_sizes().size(), 1);
//  EXPECT_THAT(dataPb.compressed_timestamps_container().sections_sizes(), ElementsAre(5));
//
//  EXPECT_EQ(dataPb.sensors().size(), 8);
//
//  EXPECT_TRUE(dataPb.sensors(0).has_photoplethysmograph());
//  EXPECT_TRUE(dataPb.sensors(0).photoplethysmograph().has_color());
//  EXPECT_EQ(dataPb.sensors(0).photoplethysmograph().color(), Color::Data_Sensor_Photoplethysmograph_Color_COLOR_RED);
//
//  EXPECT_THAT(dataPb.sensors(0).int_values_container().values(), ElementsAre(0,3,-2,2,-1));
//
//  EXPECT_TRUE(dataPb.sensors(1).has_photoplethysmograph());
//  EXPECT_TRUE(dataPb.sensors(1).photoplethysmograph().has_color());
//  EXPECT_EQ(dataPb.sensors(1).photoplethysmograph().color(), Color::Data_Sensor_Photoplethysmograph_Color_COLOR_GREEN);
//
//  EXPECT_THAT(dataPb.sensors(1).int_values_container().values(), ElementsAre(3,2,-3,-1,3));
//
//  EXPECT_TRUE(dataPb.sensors(2).has_photoplethysmograph());
//  EXPECT_TRUE(dataPb.sensors(2).photoplethysmograph().has_color());
//  EXPECT_EQ(dataPb.sensors(2).photoplethysmograph().color(), Color::Data_Sensor_Photoplethysmograph_Color_COLOR_BLUE);
//
//  EXPECT_THAT(dataPb.sensors(2).int_values_container().values(), ElementsAre(0,0,0,0,0));
//
//  EXPECT_TRUE(dataPb.sensors(3).has_photoplethysmograph());
//  EXPECT_TRUE(dataPb.sensors(3).photoplethysmograph().has_wavelength_nm());
//  EXPECT_EQ(dataPb.sensors(3).photoplethysmograph().wavelength_nm(), 400);
//
//  EXPECT_THAT(dataPb.sensors(3).int_values_container().values(), ElementsAre(4,2,-3,-1,2));
//
//  EXPECT_TRUE(dataPb.sensors(4).has_accelerometer());
//  EXPECT_EQ(dataPb.sensors(4).accelerometer().type(), AccelerometerPb::TYPE_X_COORDINATE);
//
//  EXPECT_THAT(dataPb.sensors(4).int_values_container().values(), ElementsAre(0,0,0,-200,200));
//
//  EXPECT_TRUE(dataPb.sensors(5).has_accelerometer());
//  EXPECT_EQ(dataPb.sensors(5).accelerometer().type(), AccelerometerPb::TYPE_Y_COORDINATE);
//
//  EXPECT_THAT(dataPb.sensors(5).int_values_container().values(), ElementsAre(0,0,0,200,-200));
//
//  EXPECT_TRUE(dataPb.sensors(6).has_accelerometer());
//  EXPECT_EQ(dataPb.sensors(6).accelerometer().type(), AccelerometerPb::TYPE_Z_COORDINATE);
//
//  EXPECT_THAT(dataPb.sensors(6).int_values_container().values(), ElementsAre(0, 100, -100, -200, 200));
//
//  EXPECT_TRUE(dataPb.sensors(7).has_accelerometer());
//  EXPECT_EQ(dataPb.sensors(7).accelerometer().type(), AccelerometerPb::TYPE_EUCLIDEAN_DIFFERENCES_NORM);
//
//  EXPECT_THAT(dataPb.sensors(7).double_values_container().values(), ElementsAre(3.21274389,8.723849,400.782934,43.839240,64.34894));
//
//}