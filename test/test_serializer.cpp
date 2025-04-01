//
// Created by Steve Merschel on 11.09.23.
//

#include <gtest/gtest.h>

#include "../include/Serializer.h"
#include "../include/models/Header.h"
#include "../include/models/Sensors.h"
#include "../include/models/TimezoneOffset.h"
#include "pcoreConfig.h"

TEST(SerializerTest, Test) {
  /**
   * Build Sensors
   */
  sensors sensors;

  // PPG with wavelength
  Sensor sensorPpgWavelength;
  Photoplethysmograph photoplethysmograph300;
  photoplethysmograph300.light = wavelength{300};
  photoplethysmograph300.values = uncompressedValues{3, 2, 1, 1, 2, 1};
  sensorPpgWavelength.channels = photoplethysmographs{photoplethysmograph300};
  sensorPpgWavelength.timestamps = unixTimestamps{1, 2, 3, 4, 5, 6};
  sensors.push_back(sensorPpgWavelength);

  // PPG with Red, Green, Blue
  Sensor sensorPpgColor;
  Photoplethysmograph photoplethysmographRed;
  photoplethysmographRed.light = Color::Body_Sensor_Photoplethysmograph_Color_COLOR_RED;
  photoplethysmographRed.values = uncompressedValues{37, 387, 83, 38, 94, 36};
  Photoplethysmograph photoplethysmographGreen;
  photoplethysmographGreen.light = Color::Body_Sensor_Photoplethysmograph_Color_COLOR_GREEN;
  photoplethysmographGreen.values = uncompressedValues{5, 0, 2, 6, 3, 0};
  Photoplethysmograph photoplethysmographBlue;
  photoplethysmographBlue.light = Color::Body_Sensor_Photoplethysmograph_Color_COLOR_BLUE;
  photoplethysmographBlue.values = uncompressedValues{0, 0, 0, 0, 0, 0};
  sensorPpgColor.channels = photoplethysmographs{photoplethysmographRed, photoplethysmographGreen, photoplethysmographBlue};
  sensorPpgColor.timestamps = unixTimestamps{2, 4, 6, 7, 8, 9};
  sensors.push_back(sensorPpgColor);

  // ACC with EDN
  Sensor sensorAccNorm;
  Accelerometer accelerometerEdn;
  accelerometerEdn.type = AccelerometerType::Body_Sensor_Accelerometer_Type_TYPE_EUCLIDEAN_DIFFERENCES_NORM;
  accelerometerEdn.values = uncompressedValues{4, 3, 23, 1, 435, 65};
  sensorAccNorm.channels = accelerometers{accelerometerEdn};
  sensorAccNorm.timestamps = unixTimestamps{2, 3, 4, 5, 6, 7};
  sensors.push_back(sensorAccNorm);

  // ACC with X, Y, Z COORDINATE
  Sensor sensorAccCoordinate;
  Accelerometer accelerometerX;
  accelerometerX.type = AccelerometerType::Body_Sensor_Accelerometer_Type_TYPE_X_COORDINATE;
  accelerometerX.values = uncompressedValues{4, 2, 4, 6, 4, 2, 21, 4, 5, 6, 76, 4};
  Accelerometer accelerometerY;
  accelerometerY.type = AccelerometerType::Body_Sensor_Accelerometer_Type_TYPE_Y_COORDINATE;
  accelerometerY.values = uncompressedValues{4, 2, 4, 6, 4, 2, 21, 4, 5, 6, 76, 4};
  Accelerometer accelerometerZ;
  accelerometerZ.type = AccelerometerType::Body_Sensor_Accelerometer_Type_TYPE_Z_COORDINATE;
  accelerometerZ.values = uncompressedValues{4, 2, 4, 6, 4, 2, 21, 4, 5, 6, 76, 4};
  sensorAccCoordinate.channels = accelerometers{accelerometerX, accelerometerY, accelerometerZ};
  sensorAccCoordinate.timestamps = unixTimestamps{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
  sensors.push_back(sensorAccCoordinate);

  /**
   * Serialize
   */
  Serializer serializer = Serializer();
  timezoneOffset timezoneOffset = 120;
  auto dataPb = serializer.serialize(sensors, timezoneOffset, DATA_FORM_COMPRESSED);

  // Version
  EXPECT_TRUE(dataPb.header().has_pcore_version());
  EXPECT_EQ(dataPb.header().pcore_version().major(), PCORE_VERSION_MAJOR);
  EXPECT_EQ(dataPb.header().pcore_version().minor(), PCORE_VERSION_MINOR);
  EXPECT_EQ(dataPb.header().pcore_version().patch(), PCORE_VERSION_PATCH);

  // timezone offset
  EXPECT_EQ(dataPb.header().timezone_offset_min(), timezoneOffset);

  std::vector<unixTimestamp> expectedFirstUnixTimestamps = {1, 2};
  std::vector<size_t> expectedSectionsSizesSize = {1, 2};
  std::vector<std::vector<size_t>> expectedSectionsSizes = {{6}, {3, 3}};
  std::vector<size_t> expectedInnerSectionsDifferencesSize = {1, 2};
  std::vector<std::vector<size_t>> expectedInnerSectionsDifferences = {{1}, {2, 1}};
  std::vector<size_t> expectedOuterSectionsDifferencesSize = {1, 2};
  std::vector<std::vector<size_t>> expectedOuterSectionsDifferences = {{0}, {0, 5}};
  std::vector<bool> expectedHasPhotoplethysmographContainer = {true, true};
  std::vector<bool> expectedHasAccelerometerContainer = {false, false};
  std::vector<size_t> expectedPhotoplethysmographSize = {1, 3};
  std::vector<size_t> expectedAccelerometerSize = {0, 0};
  std::vector<std::vector<bool>> expectedPhotoplethysmographHasColor = {{false}, {true, true, true}};
  std::vector<std::vector<Color>> expectedPhotoplethysmographColor = {
      {Color::Body_Sensor_Photoplethysmograph_Color_COLOR_UNSPECIFIED},
      {Color::Body_Sensor_Photoplethysmograph_Color_COLOR_RED, Color::Body_Sensor_Photoplethysmograph_Color_COLOR_GREEN,
       Color::Body_Sensor_Photoplethysmograph_Color_COLOR_BLUE}};
  std::vector<std::vector<bool>> expectedPhotoplethysmographHasWavelength = {{true}, {false, false, false}};
  std::vector<std::vector<wavelength>> expectedPhotoplethysmographWavelength = {{300}, {0, 0, 0}};
  std::vector<std::vector<size_t>> expectedPhotoplethysmographCompressedValuesSize = {{6}, {6, 6, 6}};
  std::vector<std::vector<compressedValues>> expectedPhotoplethysmographCompressedValues = {
      {compressedValues{3, -1, -1, 0, 1, -1}},
      {compressedValues{37, 350, -304, -45, 56, -58}, compressedValues{5, -5, 2, 4, -3, -3}, compressedValues{0, 0, 0, 0, 0, 0}}};

  for (size_t i = 0; i < dataPb.body().sensors_size(); i++) {
    auto const& sensor = dataPb.body().sensors(i);

    EXPECT_TRUE(sensor.has_compressed_timestamps_container());
    EXPECT_FALSE(sensor.has_uncompressed_timestamps_container());

    EXPECT_EQ(sensor.compressed_timestamps_container().first_unix_timestamp_ms(), expectedFirstUnixTimestamps.at(i));

    EXPECT_EQ(sensor.compressed_timestamps_container().sections_sizes_size(), expectedSectionsSizesSize.at(i));
    for (size_t j = 0; j < sensor.compressed_timestamps_container().sections_sizes_size(); j++) {
      EXPECT_EQ(sensor.compressed_timestamps_container().sections_sizes(j), expectedSectionsSizes.at(i).at(j));
    }

    EXPECT_EQ(sensor.compressed_timestamps_container().inner_sections_differences_ms_size(), expectedInnerSectionsDifferencesSize.at(i));
    for (size_t j = 0; j < sensor.compressed_timestamps_container().inner_sections_differences_ms_size(); j++) {
      EXPECT_EQ(sensor.compressed_timestamps_container().inner_sections_differences_ms(j), expectedInnerSectionsDifferences.at(i).at(j));
    }

    EXPECT_EQ(sensor.compressed_timestamps_container().outer_sections_differences_ms_size(), expectedOuterSectionsDifferencesSize.at(i));
    for (size_t j = 0; j < sensor.compressed_timestamps_container().outer_sections_differences_ms_size(); j++) {
      EXPECT_EQ(sensor.compressed_timestamps_container().outer_sections_differences_ms(j), expectedOuterSectionsDifferences.at(i).at(j));
    }

    EXPECT_EQ(sensor.has_photoplethysmograph_container(), expectedHasPhotoplethysmographContainer.at(i));
    EXPECT_EQ(sensor.has_accelerometer_container(), expectedHasAccelerometerContainer.at(i));

    EXPECT_EQ(sensor.photoplethysmograph_container().photoplethysmographs_size(), expectedPhotoplethysmographSize.at(i));
    EXPECT_EQ(sensor.accelerometer_container().accelerometers_size(), expectedAccelerometerSize.at(i));

    for (size_t j = 0; j < sensor.photoplethysmograph_container().photoplethysmographs_size(); j++) {
      auto const photoplethysmograph = sensor.photoplethysmograph_container().photoplethysmographs(j);
      EXPECT_EQ(photoplethysmograph.has_color(), expectedPhotoplethysmographHasColor.at(i).at(j));
      EXPECT_EQ(photoplethysmograph.has_wavelength_nm(), expectedPhotoplethysmographHasWavelength.at(i).at(j));

      EXPECT_EQ(photoplethysmograph.wavelength_nm(), expectedPhotoplethysmographWavelength.at(i).at(j));
      EXPECT_EQ(photoplethysmograph.color(), expectedPhotoplethysmographColor.at(i).at(j));

      EXPECT_TRUE(photoplethysmograph.has_compressed_values_container());
      EXPECT_FALSE(photoplethysmograph.has_uncompressed_values_container());

      EXPECT_EQ(photoplethysmograph.compressed_values_container().values_size(), expectedPhotoplethysmographCompressedValuesSize.at(i).at(j));

      for (size_t k = 0; k < photoplethysmograph.compressed_values_container().values_size(); k++) {
        EXPECT_EQ(photoplethysmograph.compressed_values_container().values(k), expectedPhotoplethysmographCompressedValues.at(i).at(j).at(k));
      }
    }
  }
}