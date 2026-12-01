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

#include <google/protobuf/stubs/logging.h>
#include <gtest/gtest.h>
#include <limits>
#include <string>
#include "Exceptions.h"
#include "builder/DataBuilder.h"
#include "builder/MetadataBuilder.h"
#include "builder/SensorBuilder.h"
#include "compressor/DataCompressor.h"
#include "compressor/SensorCompressor.h"
#include "helpers/TestData.h"
#include "tools/inspector/Inspector.h"

using namespace PCore;

namespace {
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
  EXPECT_EQ(Inspector::getFirstUnixTimestamp(TestData::buildTimestampsDataPb(1000, {}, {}, {})), 1000);
}

TEST(InspectorTest, GetLastUnixTimestampEmptyTest) {
  EXPECT_EQ(Inspector::getLastUnixTimestamp(DataPb()), 0);
}

TEST(InspectorTest, GetLastUnixTimestampTest) {
  EXPECT_EQ(Inspector::getLastUnixTimestamp(TestData::buildTimestampsDataPb(1000, {4, 2}, {10, 20}, {0, 50})), 1070);
}

TEST(InspectorTest, GetLastUnixTimestampLastSectionWithSingleTimestampTest) {
  EXPECT_EQ(Inspector::getLastUnixTimestamp(TestData::buildTimestampsDataPb(1000, {4, 1}, {10, 0}, {0, 50})), 1050);
}

TEST(InspectorTest, GetLastUnixTimestampOneSectionTest) {
  EXPECT_EQ(Inspector::getLastUnixTimestamp(TestData::buildTimestampsDataPb(1000, {4}, {10}, {0})), 1030);
}

TEST(InspectorTest, GetLastUnixTimestampEmptyContainerTest) {
  // a container without sections is not valid data, but it must not read beyond the vectors
  const auto dataPb = TestData::buildTimestampsDataPb(1000, {}, {}, {});
  EXPECT_EQ(Inspector::getFirstUnixTimestamp(dataPb), 1000);
  EXPECT_EQ(Inspector::getLastUnixTimestamp(dataPb), 1000);
}

TEST(InspectorTest, GetLastUnixTimestampVectorsOfDifferentLengthTest) {
  // invalid data (decompression rule 2), e.g. read without validation: the first Unix timestamp instead of reading beyond the vectors
  EXPECT_EQ(Inspector::getLastUnixTimestamp(TestData::buildTimestampsDataPb(1000, {1, 1, 1}, {}, {0})), 1000);
  EXPECT_EQ(Inspector::getLastUnixTimestamp(TestData::buildTimestampsDataPb(1000, {1, 1, 1}, {10, 10, 10}, {0})), 1000);
  EXPECT_EQ(Inspector::getLastUnixTimestamp(TestData::buildTimestampsDataPb(1000, {1, 1, 1}, {0}, {0, 10, 10})), 1000);
  EXPECT_EQ(Inspector::getLastUnixTimestamp(TestData::buildTimestampsDataPb(1000, {2}, {10, 10}, {0, 10})), 1000);
}

TEST(InspectorTest, GettersOnInvalidDataTest) {
  // the getters never throw and never read outside of the data, whatever the data holds
  const std::vector<DataPb> invalidData = {
      TestData::buildTimestampsDataPb(1000, {0}, {10}, {0}),  // a section of size 0
      TestData::buildTimestampsDataPb(std::numeric_limits<uint64_t>::max(), {3}, {std::numeric_limits<uint32_t>::max()}, {0}),
      TestData::buildDataPb(1000, {1, 1}, {0}, {0, 10, 20}, {}),  // vectors of different length, sensor without values
  };
  for (const auto& dataPb : invalidData) {
    (void)Inspector::getFirstUnixTimestamp(dataPb);
    (void)Inspector::getLastUnixTimestamp(dataPb);
    (void)Inspector::getNumberOfSections(dataPb);
    (void)Inspector::getNumberOfElements(dataPb);
    (void)Inspector::getSensorTypes(dataPb);
  }
}

TEST(InspectorTest, GetLastUnixTimestampLargeProductTest) {
  // C++-specific: the product of inner section duration and section size does not fit into 32 bit
  constexpr uint32_t twoPower20 = 1u << 20;
  EXPECT_EQ(Inspector::getLastUnixTimestamp(TestData::buildTimestampsDataPb(5, {twoPower20 + 1}, {twoPower20}, {0})), 5 + (int64_t{1} << 40));
}

TEST(InspectorTest, GetNumberOfSectionsEmptyTest) {
  EXPECT_EQ(Inspector::getNumberOfSections(DataPb()), 0u);
}

TEST(InspectorTest, GetNumberOfSectionsTest) {
  EXPECT_EQ(Inspector::getNumberOfSections(TestData::buildTimestampsDataPb(1000, {4, 1, 5}, {10, 20, 0}, {0, 50, 50})), 3u);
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

/*
 * C++-specific: the strings of the device must be valid UTF-8. The spec has no test case for it, since JSON, the format of
 * the spec test cases, cannot hold text that is not valid UTF-8.
 */
namespace {
  struct Utf8Case {
    std::string text;
    bool isValid;
    const char* description;
  };

  const std::vector<Utf8Case> UTF8_CASES = {
      {"", true, "empty"},
      {"xyz", true, "ASCII"},
      {std::string("a\0b", 3), true, "U+0000"},
      {"Ger\xC3\xA4t", true, "two bytes (U+00E4)"},
      {"\xE2\x82\xAC", true, "three bytes (U+20AC)"},
      {"\xED\x9F\xBF", true, "U+D7FF, just below the surrogates"},
      {"\xEE\x80\x80", true, "U+E000, just above the surrogates"},
      {"\xEF\xBF\xBF", true, "U+FFFF"},
      {"\xF0\x9F\x98\x80", true, "four bytes (U+1F600)"},
      {"\xF4\x8F\xBF\xBF", true, "U+10FFFF, the largest code point"},
      {"Ger\xE4t", false, "Latin-1"},
      {"\x80", false, "continuation byte without start byte"},
      {"\xC3", false, "two-byte sequence cut off"},
      {"\xE2\x82", false, "three-byte sequence cut off"},
      {"\xF0\x9F\x98", false, "four-byte sequence cut off"},
      {"\xC3\x28", false, "second byte is not a continuation byte"},
      {"\xC0\x80", false, "overlong U+0000"},
      {"\xC1\xBF", false, "overlong U+007F"},
      {"\xE0\x9F\xBF", false, "overlong U+07FF"},
      {"\xF0\x8F\xBF\xBF", false, "overlong U+FFFF"},
      {"\xED\xA0\x80", false, "surrogate U+D800"},
      {"\xED\xBF\xBF", false, "surrogate U+DFFF"},
      {"\xF4\x90\x80\x80", false, "U+110000, beyond the largest code point"},
      {"\xF5\x80\x80\x80", false, "start byte 0xF5"},
      {"\xFF", false, "byte 0xFF"},
  };

  Data dataWithDevice(const std::string& name, const std::string& manufacturer, const std::string& id) {
    const auto metadata = MetadataBuilder().withDeviceName(name).withDeviceManufacturer(manufacturer).withDeviceId(id).build();
    const auto sensor = SensorBuilder().withIntValues({1, 2}).withElectrocardiogramChannel(1).build();
    return DataBuilder().withMetadata(metadata).withTimestamps({10, 20}).withSensor(sensor).build();
  }
}  // namespace

TEST(InspectorTest, DeviceStringsMustBeValidUtf8Test) {
  for (const auto& utf8Case : UTF8_CASES) {
    SCOPED_TRACE(utf8Case.description);
    for (const auto& data : {dataWithDevice(utf8Case.text, "ABC", "123"), dataWithDevice("xyz", utf8Case.text, "123"), dataWithDevice("xyz", "ABC", utf8Case.text)}) {
      if (utf8Case.isValid) {
        EXPECT_NO_THROW(Inspector::validateDecompressed(data));
      } else {
        EXPECT_THROW(Inspector::validateDecompressed(data), WrongValueException);
      }
    }

    // a DataPb built by hand, which skips the validation of the decompressed data
    auto dataPb = DataCompressor::compress(dataWithDevice("xyz", "ABC", "123"));
    dataPb.mutable_metadata()->mutable_device()->set_name(utf8Case.text);
    if (utf8Case.isValid) {
      EXPECT_NO_THROW(Inspector::validateCompressed(dataPb));
    } else {
      EXPECT_THROW(Inspector::validateCompressed(dataPb), WrongValueException);
    }
  }
}

TEST(InspectorTest, Utf8CheckAgreesWithProtobufTest) {
  // the check rejects exactly the strings that protobuf cannot read back, no more and no less
  google::protobuf::LogSilencer silenceProtobufUtf8Errors;
  for (const auto& utf8Case : UTF8_CASES) {
    SCOPED_TRACE(utf8Case.description);
    auto dataPb = DataCompressor::compress(dataWithDevice("xyz", "ABC", "123"));
    dataPb.mutable_metadata()->mutable_device()->set_name(utf8Case.text);
    DataPb readPb;
    EXPECT_EQ(readPb.ParseFromString(dataPb.SerializeAsString()), utf8Case.isValid);
  }
}
