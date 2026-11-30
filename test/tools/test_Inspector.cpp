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
#include <limits>
#include "builder/SensorBuilder.h"
#include "compressor/SensorCompressor.h"
#include "tools/inspector/Inspector.h"

using namespace PCore;

namespace {
  DataPb dataPbWithContainer(const uint64_t first, const std::vector<uint32_t>& inner, const std::vector<uint32_t>& outer, const std::vector<uint32_t>& sizes) {
    DataPb dataPb;
    auto* container = dataPb.mutable_compressed_timestamps_container();
    container->set_first_unix_timestamp_ms(first);
    container->mutable_inner_sections_durations_ms()->Add(inner.begin(), inner.end());
    container->mutable_outer_sections_durations_ms()->Add(outer.begin(), outer.end());
    container->mutable_sections_sizes()->Add(sizes.begin(), sizes.end());
    return dataPb;
  }

  DataPb dataPbWithSensors(const std::vector<Sensor>& sensors) {
    DataPb dataPb;
    for (const auto& sensor : sensors) {
      SensorCompressor::compress(dataPb.add_sensors(), sensor);
    }
    return dataPb;
  }
}  // namespace

TEST(InspectorTest, GetFirstUnixTimestampEmptyTest) {
  EXPECT_EQ(Inspector::getFirstUnixTimestamp(DataPb()), 0);
}

TEST(InspectorTest, GetFirstUnixTimestampTest) {
  EXPECT_EQ(Inspector::getFirstUnixTimestamp(dataPbWithContainer(1000, {}, {}, {})), 1000);
}

TEST(InspectorTest, GetLastUnixTimestampEmptyTest) {
  EXPECT_EQ(Inspector::getLastUnixTimestamp(DataPb()), 0);
}

TEST(InspectorTest, GetLastUnixTimestampTest) {
  EXPECT_EQ(Inspector::getLastUnixTimestamp(dataPbWithContainer(1000, {10, 20}, {0, 50}, {4, 2})), 1070);
}

TEST(InspectorTest, GetLastUnixTimestampLastSectionWithSingleTimestampTest) {
  EXPECT_EQ(Inspector::getLastUnixTimestamp(dataPbWithContainer(1000, {10, 0}, {0, 50}, {4, 1})), 1050);
}

TEST(InspectorTest, GetLastUnixTimestampOneSectionTest) {
  EXPECT_EQ(Inspector::getLastUnixTimestamp(dataPbWithContainer(1000, {10}, {0}, {4})), 1030);
}

TEST(InspectorTest, GetLastUnixTimestampEmptyContainerTest) {
  // a container without sections is not valid data, but it must not read beyond the vectors
  const auto dataPb = dataPbWithContainer(1000, {}, {}, {});
  EXPECT_EQ(Inspector::getFirstUnixTimestamp(dataPb), 1000);
  EXPECT_EQ(Inspector::getLastUnixTimestamp(dataPb), 1000);
}

TEST(InspectorTest, GetLastUnixTimestampLargeProductTest) {
  // C++-specific: the product of inner section duration and sections size is calculated with 64 bit
  constexpr uint32_t twoPower20 = 1u << 20;
  EXPECT_EQ(Inspector::getLastUnixTimestamp(dataPbWithContainer(5, {twoPower20}, {0}, {twoPower20 + 1})), 5 + (int64_t{1} << 40));
}

TEST(InspectorTest, GetNumberOfSectionsEmptyTest) {
  EXPECT_EQ(Inspector::getNumberOfSections(DataPb()), 0u);
}

TEST(InspectorTest, GetNumberOfSectionsTest) {
  EXPECT_EQ(Inspector::getNumberOfSections(dataPbWithContainer(1000, {10, 20, 0}, {0, 50, 50}, {4, 1, 5})), 3u);
}

TEST(InspectorTest, GetNumberOfElementsEmptyTest) {
  EXPECT_EQ(Inspector::getNumberOfElements(DataPb()), 0u);
}

TEST(InspectorTest, GetNumberOfElementsOverIntValuesTest) {
  EXPECT_EQ(Inspector::getNumberOfElements(dataPbWithSensors({SensorBuilder().withIntValues({1, 2, 3}).build()})), 3u);
}

TEST(InspectorTest, GetNumberOfElementsWithoutValuesTest) {
  EXPECT_EQ(Inspector::getNumberOfElements(dataPbWithSensors({SensorBuilder().withElectrocardiogramChannel(1).build()})), 0u);
}

TEST(InspectorTest, GetNumberOfElementsOverDoubleValuesTest) {
  EXPECT_EQ(Inspector::getNumberOfElements(dataPbWithSensors({SensorBuilder().withDoubleValues({1.4, 2.2, 3.7}).build()})), 3u);
}

TEST(InspectorTest, GetSensorTypesWithEmptyTest) {
  EXPECT_TRUE(Inspector::getSensorTypes(DataPb()).empty());
}

TEST(InspectorTest, GetSensorTypesWithSensorsTest) {
  const auto dataPb = dataPbWithSensors({
      SensorBuilder().withElectrocardiogramChannel(1).build(),
      SensorBuilder().withAccelerometerType(AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_Y_COORDINATE).build(),
      SensorBuilder().withElectrocardiogramChannel(2).build(),
      SensorBuilder().withPhotoplethysmographColor(Color::Data_Sensor_Photoplethysmograph_Color_COLOR_RED).build(),
      SensorBuilder().withIntValues({1}).build(),
  });

  const std::vector<SensorType> expected = {
      Electrocardiogram{1}, Accelerometer{AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_Y_COORDINATE, 0},
      Electrocardiogram{2}, Photoplethysmograph{Color::Data_Sensor_Photoplethysmograph_Color_COLOR_RED, 0},
      std::nullopt,
  };
  EXPECT_TRUE(Inspector::getSensorTypes(dataPb) == expected);
}
