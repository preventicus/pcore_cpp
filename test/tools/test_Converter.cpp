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

#include <google/protobuf/descriptor.h>
#include <google/protobuf/util/json_util.h>
#include <google/protobuf/util/message_differencer.h>
#include <gtest/gtest.h>
#include <algorithm>
#include <functional>
#include <nlohmann/json.hpp>
#include <utility>
#include "Exceptions.h"
#include "PcoreVersion.h"
#include "builder/DataBuilder.h"
#include "builder/SensorBuilder.h"
#include "compressor/DataCompressor.h"
#include "decompressor/DataDecompressor.h"
#include "helpers/TestData.h"
#include "tools/converter/Converter.h"
#include "tools/inspector/Inspector.h"

using namespace PCore;
using google::protobuf::util::MessageDifferencer;
using Json = nlohmann::json;

/*
 * The test cases follow ConverterTest of pcore_ts (tests/tools/converter/Converter.test.ts); the JSON forms are the same.
 */
namespace {
  DataPb compressedPpgData() {
    const auto sensor = SensorBuilder().withIntValues({1, 2, 3}).withPhotoplethysmographColor(PhotoplethysmographPb::COLOR_BLUE).build();
    return DataCompressor::compress(DataBuilder().withSensor(sensor).withTimestamps({10, 20, 30}).build());
  }

  std::string compressedEcgJson() {
    return Converter::convertToJson(TestData::compressedEcgData(), DataForm::Compressed);
  }

  std::string replaced(std::string text, const std::string& from, const std::string& to) {
    const auto position = text.find(from);
    EXPECT_NE(position, std::string::npos) << from << " not in " << text;
    if (position != std::string::npos) {
      text.replace(position, from.size(), to);
    }
    return text;
  }

  const Json ECG_SENSOR_JSON = {{"valuesType", "intValuesContainer"}, {"values", {1, 2, 3}}, {"electrocardiogram", {{"channel", 1}}}};
}  // namespace

TEST(ConverterTest, NormalDataTest) {
  const auto dataPb = DataCompressor::compress(TestData::buildNormalData());

  const auto decompressedJson = Converter::convertToJson(dataPb, DataForm::Decompressed);
  const auto compressedJson = Converter::convertToJson(dataPb, DataForm::Compressed);

  EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(decompressedJson), dataPb));
  EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(compressedJson), dataPb));

  const auto sensorsJson = Json::parse(decompressedJson)["sensors"];
  EXPECT_EQ(sensorsJson[1]["photoplethysmograph"], (Json{{"color", "BLUE"}, {"channel", 1}}));
  EXPECT_EQ(sensorsJson[2]["photoplethysmograph"], (Json{{"wavelengthNm", 700}, {"channel", 0}}));
  EXPECT_EQ(sensorsJson[3]["accelerometer"], (Json{{"type", "Z_COORDINATE"}, {"channel", 2}}));
}

TEST(ConverterTest, DecompressedJsonFormTest) {
  // the same form as written by pcore_ts, including the order of the keys
  const auto json = Converter::convertToJson(TestData::compressedEcgData(), DataForm::Decompressed);
  // the versions come from .pcore-version and CMakeLists.txt, so that this test does not have to change with them
  const auto versionJson = [](const Version& version) {
    return "{\"major\":" + std::to_string(version.major) + ",\"minor\":" + std::to_string(version.minor) + ",\"patch\":" + std::to_string(version.patch) + "}";
  };
  EXPECT_EQ(json, "{\"metadata\":{\"timezoneOffsetMin\":0,\"pcoreVersion\":" + versionJson(PcoreVersion::asVersion()) + ",\"minReaderVersion\":" + versionJson(PcoreMinReaderVersion::asVersion()) +
                      "},\"timestamps\":[10,20,30],"
                      "\"sensors\":[{\"valuesType\":\"intValuesContainer\",\"values\":[1,2,3],\"electrocardiogram\":{\"channel\":1}}]}");

  const auto normalJson = Json::parse(Converter::convertToJson(DataCompressor::compress(TestData::buildNormalData()), DataForm::Decompressed));
  EXPECT_EQ(normalJson["metadata"]["device"], (Json{{"name", "xyz"}, {"manufacturer", "ABC"}, {"id", "123"}, {"firmwareVersion", {{"major", 3}, {"minor", 2}, {"patch", 1}}}}));
  EXPECT_EQ(normalJson["metadata"]["timezoneOffsetMin"], 400);
  EXPECT_EQ(normalJson["sensors"][2]["valuesType"], "doubleValuesContainer");
}

TEST(ConverterTest, CompressedJsonIsProtobufJsonTest) {
  // the compressed form is the protobuf JSON format, so every protobuf implementation can read it with the pcore proto file
  const auto dataPb = DataCompressor::compress(TestData::buildNormalData());

  const auto json = Converter::convertToJson(dataPb, DataForm::Compressed);

  // read back by the standard JSON reader of the protobuf library instead of the Converter
  DataPb dataReadPb;
  ASSERT_TRUE(google::protobuf::util::JsonStringToMessage(json, &dataReadPb).ok());
  EXPECT_TRUE(MessageDifferencer::Equals(dataReadPb, dataPb));
  const auto parsedJson = Json::parse(json);
  // a sensor holds its values container and its sensor type directly
  EXPECT_EQ(parsedJson["sensors"][1], (Json{{"intValuesContainer", {{"values", {"1", "1", "1"}}}}, {"photoplethysmograph", {{"color", "COLOR_BLUE"}, {"channel", 1}}}}));
  EXPECT_EQ(parsedJson["sensors"][3]["accelerometer"], (Json{{"type", "TYPE_Z_COORDINATE"}, {"channel", 2}}));
  // 64-bit integers are strings, fields with their default value (channel 0) are omitted
  EXPECT_EQ(parsedJson["compressedTimestampsContainer"]["firstUnixTimestampMs"], "10");
  EXPECT_EQ(parsedJson["sensors"][2]["photoplethysmograph"], (Json{{"wavelengthNm", 700}}));
}

TEST(ConverterTest, CompressedJsonIndentTest) {
  const auto dataPb = TestData::compressedEcgData();
  const auto minifiedJson = Converter::convertToJson(dataPb, DataForm::Compressed);
  const auto indentedJson = Converter::convertToJson(dataPb, DataForm::Compressed, 2);

  EXPECT_EQ(minifiedJson.find('\n'), std::string::npos);
  EXPECT_NE(indentedJson.find("\n  \"sensors\": ["), std::string::npos);
  EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(indentedJson), dataPb));
}

TEST(ConverterTest, DecompressedJsonIndentTest) {
  const auto dataPb = TestData::compressedEcgData();
  const auto indentedJson = Converter::convertToJson(dataPb, DataForm::Decompressed, 2);
  EXPECT_NE(indentedJson.find("\n  \"timestamps\": ["), std::string::npos);
  EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(indentedJson), dataPb));
}

TEST(ConverterTest, ConvertFromCompressedJsonOfOtherImplementationTest) {
  // protobuf JSON written by another implementation may use the field names of the proto file,
  // numbers for 64-bit integers and numbers for enum values
  const Json json = {
      {"metadata", {{"timezone_offset_min", 60}, {"pcore_version", {{"major", 2}, {"minor", 1}}}}},
      {"compressed_timestamps_container", {{"first_unix_timestamp_ms", 10}, {"outer_sections_durations_ms", {0}}, {"inner_sections_durations_ms", {10}}, {"sections_sizes", {3}}}},
      {"sensors", {{{"int_values_container", {{"values", {1, 1, 1}}}}, {"photoplethysmograph", {{"color", 3}, {"channel", 4}}}}}},
  };

  const auto dataPb = Converter::convertFromJson(json.dump());

  EXPECT_EQ(dataPb.metadata().timezone_offset_min(), 60);
  EXPECT_EQ(dataPb.compressed_timestamps_container().first_unix_timestamp_ms(), 10u);
  EXPECT_EQ(dataPb.compressed_timestamps_container().sections_sizes(0), 3u);
  EXPECT_EQ(dataPb.sensors(0).int_values_container().values_size(), 3);
  EXPECT_EQ(dataPb.sensors(0).photoplethysmograph().color(), PhotoplethysmographPb::COLOR_BLUE);
  EXPECT_EQ(dataPb.sensors(0).photoplethysmograph().channel(), 4u);
}

TEST(ConverterTest, ConvertToJsonDecompressedWithoutSensorTypeTest) {
  // sensor types are not checked when decompressing, so that legacy files can be read
  auto dataPb = TestData::compressedEcgData();
  dataPb.mutable_sensors(0)->clear_electrocardiogram();

  const auto json = Converter::convertToJson(dataPb, DataForm::Decompressed);
  EXPECT_EQ(Json::parse(json)["sensors"][0], (Json{{"valuesType", "intValuesContainer"}, {"values", {1, 2, 3}}}));

  // compressing requires a sensor type
  EXPECT_THROW((void)Converter::convertFromJson(json), InvalidDataException);
}

TEST(ConverterTest, ConvertToJsonErrorInSensorValuesTest) {
  auto dataPb = TestData::compressedEcgData();
  dataPb.mutable_sensors(0)->clear_int_values_container();
  EXPECT_THROW((void)Converter::convertToJson(dataPb, DataForm::Decompressed), InvalidDataException);
  EXPECT_THROW((void)Converter::convertToJson(dataPb, DataForm::Compressed), InvalidDataException);
}

TEST(ConverterTest, ConvertToJsonErrorInPpgLightTest) {
  auto dataPb = compressedPpgData();
  dataPb.mutable_sensors(0)->mutable_photoplethysmograph()->clear_light();
  EXPECT_THROW((void)Converter::convertToJson(dataPb, DataForm::Decompressed), InvalidDataException);
  EXPECT_THROW((void)Converter::convertToJson(dataPb, DataForm::Compressed), InvalidDataException);
}

TEST(ConverterTest, ConvertToJsonCompressedWithoutSensorTypeTest) {
  auto dataPb = TestData::compressedEcgData();
  dataPb.mutable_sensors(0)->clear_electrocardiogram();
  EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(Converter::convertToJson(dataPb, DataForm::Compressed)), dataPb));
}

TEST(ConverterTest, ConvertToJsonOtherVersionTest) {
  // JSON is a view, not written data: every data that may be read is shown in both forms with its versions unchanged, data of
  // an older version as well as data of a newer version
  const auto olderDataPb = TestData::compressedEcgDataWithVersions(Version{2, 1, 0}, std::nullopt);
  const auto compressedJson = Json::parse(Converter::convertToJson(olderDataPb, DataForm::Compressed));
  EXPECT_EQ(compressedJson["metadata"]["pcoreVersion"], (Json{{"major", 2}, {"minor", 1}}));
  EXPECT_FALSE(compressedJson["metadata"].contains("minReaderVersion"));
  const auto decompressedJson = Json::parse(Converter::convertToJson(olderDataPb, DataForm::Decompressed));
  EXPECT_EQ(decompressedJson["metadata"]["pcoreVersion"], (Json{{"major", 2}, {"minor", 1}, {"patch", 0}}));
  EXPECT_FALSE(decompressedJson["metadata"].contains("minReaderVersion"));

  const Version implemented = PcoreVersion::asVersion();
  const auto newerDataPb = TestData::compressedEcgDataWithVersions(Version{implemented.major, implemented.minor + 1, 0}, implemented);
  EXPECT_NO_THROW((void)Converter::convertToJson(newerDataPb, DataForm::Compressed));
  EXPECT_NO_THROW((void)Converter::convertToJson(newerDataPb, DataForm::Decompressed));
  // but JSON of a newer version is not saved: compressing it is rejected
  EXPECT_THROW((void)Converter::convertFromJson(Converter::convertToJson(newerDataPb, DataForm::Decompressed)), UnsupportedVersionException);
}

TEST(ConverterTest, ConvertFromJsonErrorInSensorValuesTest) {
  // the unknown key is ignored, which leaves a sensor without values
  const auto json = replaced(compressedEcgJson(), "intValuesContainer", "itValuesContainer");
  EXPECT_THROW((void)Converter::convertFromJson(json), InvalidDataException);
}

TEST(ConverterTest, ConvertFromJsonUnknownColorTest) {
  // unknown color names are read as COLOR_UNSPECIFIED, which is not an allowed color
  const Json json = {{"timestamps", {10, 20, 30}}, {"sensors", {{{"valuesType", "intValuesContainer"}, {"values", {1, 2, 3}}, {"photoplethysmograph", {{"color", "YELLOW"}}}}}}};
  EXPECT_THROW((void)Converter::convertFromJson(json.dump()), WrongValueException);
  // the names of the decompressed form have no prefix
  const Json prefixedJson = {{"timestamps", {10, 20, 30}}, {"sensors", {{{"valuesType", "intValuesContainer"}, {"values", {1, 2, 3}}, {"photoplethysmograph", {{"color", "COLOR_RED"}}}}}}};
  EXPECT_THROW((void)Converter::convertFromJson(prefixedJson.dump()), WrongValueException);
}

TEST(ConverterTest, ConvertFromJsonUnknownAccelerometerTypeTest) {
  // unknown type names are read as TYPE_UNSPECIFIED, which is not an allowed accelerometer type
  const Json json = {{"timestamps", {10, 20, 30}}, {"sensors", {{{"valuesType", "intValuesContainer"}, {"values", {1, 2, 3}}, {"accelerometer", {{"type", "W_COORDINATE"}}}}}}};
  EXPECT_THROW((void)Converter::convertFromJson(json.dump()), WrongValueException);
}

TEST(ConverterTest, ConvertUnknownAccelerometerTypeNumberTest) {
  // An accelerometer type without name in this library (e.g. of a newer version of the specification) is valid, since the
  // specification only forbids TYPE_UNSPECIFIED. The decompressed form writes it as number, so that it is read back unchanged.
  const auto sensor = SensorBuilder().withIntValues({1, 2, 3}).withAccelerometerType(static_cast<AccelerometerType>(99), 2).build();
  const auto dataPb = DataCompressor::compress(DataBuilder().withTimestamps({10, 20, 30}).withSensor(sensor).build());

  const auto json = Converter::convertToJson(dataPb, DataForm::Decompressed);
  EXPECT_EQ(Json::parse(json)["sensors"][0]["accelerometer"], (Json{{"type", 99}, {"channel", 2}}));
  EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(json), dataPb));
  // known values stay names
  EXPECT_EQ(Json::parse(Converter::convertToJson(TestData::compressedEcgData(), DataForm::Decompressed))["sensors"][0].count("accelerometer"), 0u);
  EXPECT_EQ(Json::parse(Converter::convertToJson(DataCompressor::compress(TestData::buildNormalData()), DataForm::Decompressed))["sensors"][3]["accelerometer"]["type"], "Z_COORDINATE");
}

TEST(ConverterTest, ConvertFromDecompressedJsonEnumNumbersTest) {
  // enum values may also be given as numbers, as written for values without name
  const auto sensors = [](const Json& accelerometerType, const Json& color) {
    return Json{{"timestamps", {10, 20}},
                {"sensors",
                 {{{"valuesType", "intValuesContainer"}, {"values", {1, 2}}, {"accelerometer", {{"type", accelerometerType}}}},
                  {{"valuesType", "intValuesContainer"}, {"values", {1, 2}}, {"photoplethysmograph", {{"color", color}}}}}}}
        .dump();
  };
  EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(sensors(1, 2)), Converter::convertFromJson(sensors("X_COORDINATE", "RED"))));
  EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(sensors(1.0, 2)), Converter::convertFromJson(sensors("X_COORDINATE", "RED"))));
  EXPECT_EQ(Converter::convertFromJson(sensors(-5, 2)).sensors(0).accelerometer().type(), -5);

  EXPECT_THROW((void)Converter::convertFromJson(sensors(0, 2)), WrongValueException);           // TYPE_UNSPECIFIED
  EXPECT_THROW((void)Converter::convertFromJson(sensors(1, 99)), WrongValueException);          // not an allowed color
  EXPECT_THROW((void)Converter::convertFromJson(sensors(1.5, 2)), WrongValueException);         // not an integer
  EXPECT_THROW((void)Converter::convertFromJson(sensors(2147483648, 2)), WrongValueException);  // beyond int32
  EXPECT_THROW((void)Converter::convertFromJson(sensors(Json::array(), 2)), InvalidDataException);
}

TEST(ConverterTest, ConvertFromJsonUnknownValuesTypeTest) {
  const Json json = {{"timestamps", {10, 20, 30}}, {"sensors", {{{"valuesType", "stringValuesContainer"}, {"values", {1, 2, 3}}, {"electrocardiogram", {{"channel", 1}}}}}}};
  EXPECT_THROW((void)Converter::convertFromJson(json.dump()), InvalidDataException);
}

TEST(ConverterTest, ConvertFromJsonMalformedJsonTest) {
  // malformed input is reported as InvalidDataException
  const std::vector<std::string> malformedJsons = {
      "{nope",
      "null",
      "5",
      "[]",
      "{\"timestamps\": [1]}",
      "{\"sensors\": []}",
      "{\"timestamps\": [\"1\"], \"sensors\": []}",
      "{\"timestamps\": [1], \"sensors\": [5]}",
      "{\"timestamps\": [1], \"sensors\": [{\"valuesType\": \"intValuesContainer\"}]}",
      "{\"timestamps\": [1], \"sensors\": [{\"valuesType\": \"intValuesContainer\", \"values\": [1], \"electrocardiogram\": {\"channel\": \"1\"}}]}",
      "{\"timestamps\": [1], \"sensors\": [{\"valuesType\": \"intValuesContainer\", \"values\": [1], \"accelerometer\": 5}]}",
      "{\"timestamps\": [1], \"sensors\": [{\"valuesType\": \"intValuesContainer\", \"values\": [1], \"photoplethysmograph\": {\"wavelengthNm\": \"530\"}}]}",
      // a valid sensor, so that only the metadata is wrong (without sensor, rule 1 would reject the data anyway)
      "{\"timestamps\": [1], \"sensors\": [{\"valuesType\": \"intValuesContainer\", \"values\": [1], \"electrocardiogram\": {\"channel\": 1}}], \"metadata\": 5}",
      "{\"compressedTimestampsContainer\": 5, \"sensors\": []}",
      "{\"compressedTimestampsContainer\": {\"firstUnixTimestampMs\": 1, \"sectionsSizes\": [1], \"innerSectionsDurationsMs\": [0]}, \"sensors\": []}",
  };
  for (const auto& json : malformedJsons) {
    EXPECT_THROW((void)Converter::convertFromJson(json), InvalidDataException) << json;
  }
}

TEST(ConverterTest, ConvertFromCompressedJsonMalformedSensorTest) {
  const auto dataPb = TestData::compressedEcgData();
  const auto json = compressedEcgJson();
  auto parsedJson = Json::parse(json);

  EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(json), dataPb));

  auto sensorsNoArray = parsedJson;
  sensorsNoArray["sensors"] = 5;
  auto metadataNoObject = parsedJson;
  metadataNoObject["metadata"] = 5;
  auto sensorNoObject = parsedJson;
  sensorNoObject["sensors"] = {5};
  for (const auto& malformedJson : {sensorsNoArray.dump(), replaced(json, "\"intValuesContainer\":{", "\"otherContainer\":{"),
                                    replaced(json, "\"electrocardiogram\":{\"channel\":1}", "\"electrocardiogram\":5"), metadataNoObject.dump(), sensorNoObject.dump()}) {
    EXPECT_THROW((void)Converter::convertFromJson(malformedJson), InvalidDataException) << malformedJson;
  }
}

TEST(ConverterTest, ConvertFromDecompressedJsonWithoutChannelTest) {
  // decompressed JSON written before the channel fields existed
  const Json json = {{"timestamps", {10, 20, 30}},
                     {"sensors",
                      {{{"valuesType", "intValuesContainer"}, {"values", {1, 2, 3}}, {"photoplethysmograph", {{"color", "GREEN"}}}},
                       {{"valuesType", "intValuesContainer"}, {"values", {4, 5, 6}}, {"accelerometer", {{"type", "X_COORDINATE"}}}},
                       {{"valuesType", "intValuesContainer"}, {"values", {7, 8, 9}}, {"electrocardiogram", Json::object()}}}}};

  const auto dataPb = Converter::convertFromJson(json.dump());

  EXPECT_EQ(dataPb.sensors(0).photoplethysmograph().channel(), 0u);
  EXPECT_EQ(dataPb.sensors(1).accelerometer().channel(), 0u);
  EXPECT_TRUE(dataPb.sensors(2).has_electrocardiogram());
  EXPECT_EQ(dataPb.sensors(2).electrocardiogram().channel(), 0u);
}

TEST(ConverterTest, ConvertFromDecompressedJsonNamingTheTimestampsContainerTest) {
  // only a key of the top-level object marks the compressed form, not the same text in a value or in a nested object
  const Json sensors = {{{"valuesType", "intValuesContainer"}, {"values", {1, 2, 3}}, {"electrocardiogram", {{"channel", 1}}}}};
  const Json asValue = {{"metadata", {{"device", {{"name", "compressedTimestampsContainer"}}}}}, {"timestamps", {10, 20, 30}}, {"sensors", sensors}};
  const Json asNestedKey = {{"metadata", {{"compressed_timestamps_container", 5}}}, {"timestamps", {10, 20, 30}}, {"sensors", sensors}};

  const auto dataPbFromValue = Converter::convertFromJson(asValue.dump());
  EXPECT_EQ(dataPbFromValue.metadata().device().name(), "compressedTimestampsContainer");
  EXPECT_EQ(Inspector::getLastUnixTimestamp(dataPbFromValue), 30);
  EXPECT_EQ(Inspector::getLastUnixTimestamp(Converter::convertFromJson(asNestedKey.dump())), 30);
}

TEST(ConverterTest, ConvertFromJsonTimestampsContainerNotInObjectTest) {
  // the timestamps container inside of an array is not compressed data, and an array is neither of the two forms
  EXPECT_THROW((void)Converter::convertFromJson("[{\"compressedTimestampsContainer\": {}}]"), InvalidDataException);
  // invalid JSON that names the timestamps container
  EXPECT_THROW((void)Converter::convertFromJson("{\"compressedTimestampsContainer\": {"), InvalidDataException);
}

TEST(ConverterTest, ConvertFromCompressedJsonWithoutChannelTest) {
  // a missing field has its default value in protobuf JSON, which also covers JSON written before the channel fields existed
  const auto json = replaced(compressedEcgJson(), "\"electrocardiogram\":{\"channel\":1}", "\"electrocardiogram\":{}");
  const auto dataPb = Converter::convertFromJson(json);
  EXPECT_TRUE(dataPb.sensors(0).has_electrocardiogram());
  EXPECT_EQ(dataPb.sensors(0).electrocardiogram().channel(), 0u);
}

TEST(ConverterTest, ConvertFromJsonEmptyMetadataTest) {
  // missing metadata fields get their default value
  const Json decompressedJson = {{"metadata", Json::object()}, {"timestamps", {10, 20, 30}}, {"sensors", {ECG_SENSOR_JSON}}};
  auto compressedJson = Json::parse(compressedEcgJson());
  compressedJson["metadata"] = Json::object();

  for (const auto& json : {decompressedJson.dump(), compressedJson.dump()}) {
    const auto dataPb = Converter::convertFromJson(json);
    EXPECT_EQ(dataPb.metadata().timezone_offset_min(), 0);
    EXPECT_FALSE(dataPb.metadata().has_device());
  }
}

TEST(ConverterTest, ConvertFromDecompressedJsonMetadataFormsOfProtobufJsonTest) {
  // the metadata is read as protobuf JSON: names of the proto file, integers as strings and null for a default value
  const Json metadata = {{"timezone_offset_min", "60"},
                         {"pcoreVersion", nullptr},
                         {"device", {{"name", "xyz"}, {"firmware_version", {{"major", "3"}, {"minor", 2}}}, {"unknownField", {{"a", 1}}}}},
                         {"unknownField", {1, 2, 3}}};
  const Json json = {{"metadata", metadata}, {"timestamps", {10, 20, 30}}, {"sensors", {ECG_SENSOR_JSON}}};

  const auto dataPb = Converter::convertFromJson(json.dump());

  EXPECT_EQ(dataPb.metadata().timezone_offset_min(), 60);
  EXPECT_EQ(dataPb.metadata().device().name(), "xyz");
  EXPECT_EQ(dataPb.metadata().device().firmware_version().major(), 3u);
  EXPECT_EQ(dataPb.metadata().device().firmware_version().minor(), 2u);
  EXPECT_EQ(dataPb.metadata().device().firmware_version().patch(), 0u);
}

TEST(ConverterTest, ConvertFromDecompressedJsonDeeplyNestedTest) {
  // JSON that is nested far deeper than any pcore data must be rejected or ignored like other JSON, without exhausting the stack
  const int depth = 200000;
  const std::string nested = std::string(depth, '[') + std::string(depth, ']');
  const std::string rest = "\"timestamps\":[10,20,30],\"sensors\":[" + ECG_SENSOR_JSON.dump() + "]}";

  // in unknown fields it is ignored, as every unknown field
  for (const auto& metadata : {"{\"timezoneOffsetMin\":60,\"unknownField\":" + nested + "}", "{\"timezoneOffsetMin\":60,\"device\":{\"unknownField\":{\"a\":" + nested + "}}}"}) {
    const auto dataPb = Converter::convertFromJson("{\"metadata\":" + metadata + "," + rest);
    EXPECT_EQ(dataPb.metadata().timezone_offset_min(), 60);
  }
  EXPECT_EQ(Inspector::getLastUnixTimestamp(Converter::convertFromJson("{\"unknownField\":" + nested + "," + rest)), 30);

  // in a metadata field it is a value of the wrong type
  for (const auto& metadata : {"{\"timezoneOffsetMin\":" + nested + "}", "{\"device\":" + nested + "}", "{\"device\":{\"firmwareVersion\":{\"major\":" + nested + "}}}"}) {
    EXPECT_THROW((void)Converter::convertFromJson("{\"metadata\":" + metadata + "," + rest), InvalidDataException);
  }
}

TEST(ConverterTest, MetadataMessageIsNotRepeatedOrRecursiveTest) {
  // Reading the metadata of decompressed JSON relies on this shape of the message (see reducedToMessageFields in Converter.cpp).
  // If a new version of the specification changes it, that function has to learn the new shape.
  std::vector<const google::protobuf::Descriptor*> path;
  const std::function<void(const google::protobuf::Descriptor*)> check = [&](const google::protobuf::Descriptor* descriptor) {
    ASSERT_EQ(std::count(path.begin(), path.end(), descriptor), 0) << descriptor->full_name() << " holds itself";
    path.push_back(descriptor);
    for (int i = 0; i < descriptor->field_count(); i++) {
      EXPECT_FALSE(descriptor->field(i)->is_repeated()) << descriptor->field(i)->full_name();
      if (descriptor->field(i)->message_type() != nullptr) {
        check(descriptor->field(i)->message_type());
      }
    }
    path.pop_back();
  };
  check(MetadataPb::descriptor());
}

TEST(ConverterTest, ConvertFromJsonNumberTooLargeTest) {
  // C++-specific: a number that does not fit into a double is valid JSON, but cannot be read; it is a value out of range
  const Json doubleSensor = {{"valuesType", "doubleValuesContainer"}, {"values", {1.5, 2.5, 3.5}}, {"electrocardiogram", {{"channel", 2}}}};
  const auto decompressedJson = Json{{"metadata", {{"timezoneOffsetMin", 60}}}, {"timestamps", {10, 20, 30}}, {"sensors", {ECG_SENSOR_JSON, doubleSensor}}}.dump();
  const std::string integerWith400Digits = "1" + std::string(399, '0');

  const std::vector<std::string> jsons = {
      replaced(decompressedJson, "2.5", "1e999"),                 // a double value
      replaced(decompressedJson, "2.5", "-1e999"),                // a negative double value
      replaced(decompressedJson, "[1,2,3]", "[1,1e999,3]"),       // an integer value
      replaced(decompressedJson, "[10,20,30]", "[10,20,1e999]"),  // a timestamp
      replaced(decompressedJson, "[10,20,30]", "[10,20," + integerWith400Digits + "]"),
      replaced(decompressedJson, "\"timezoneOffsetMin\":60", "\"timezoneOffsetMin\":1e999"),  // a metadata field
      replaced(decompressedJson, "{", "{\"unknownField\":1e999,"),                            // an unknown field
      replaced(compressedEcgJson(), "{", "{\"unknownField\":1e999,"),                         // the compressed form
      "{\"a\":1e999}",
  };
  for (const auto& json : jsons) {
    EXPECT_THROW((void)Converter::convertFromJson(json), WrongValueException) << json;
  }
}

TEST(ConverterTest, ConvertFromJsonMessagesWithoutInputValuesTest) {
  // Exception messages end up in logs and must not quote values of the input, which may be personal data. The path of a
  // field of the proto file is kept, since it helps to find the error.
  const Json sensor = ECG_SENSOR_JSON;
  auto unknownValuesType = sensor;
  unknownValuesType["valuesType"] = "Patient Max Mustermann";
  auto compressedJson = Json::parse(compressedEcgJson());
  compressedJson["metadata"] = {{"device", {{"id", 4711}}}};

  const std::vector<std::pair<std::string, std::string>> jsonsAndFieldPaths = {
      {Json{{"timestamps", {10, 20, 30}}, {"sensors", {unknownValuesType}}}.dump(), ""},
      {Json{{"metadata", {{"timezoneOffsetMin", "Patient Max Mustermann"}}}, {"timestamps", {10, 20, 30}}, {"sensors", {sensor}}}.dump(), "timezone_offset_min"},
      {Json{{"metadata", {{"device", {{"id", 4711}}}}}, {"timestamps", {10, 20, 30}}, {"sensors", {sensor}}}.dump(), "device.id"},
      {Json{{"metadata", {{"device", {{"firmwareVersion", "Patient Max Mustermann"}}}}}, {"timestamps", {10, 20, 30}}, {"sensors", {sensor}}}.dump(), "device.firmware_version"},
      {compressedJson.dump(), "metadata.device.id"},
  };
  for (const auto& [json, fieldPath] : jsonsAndFieldPaths) {
    try {
      (void)Converter::convertFromJson(json);
      ADD_FAILURE() << "no exception for " << json;
    } catch (const InvalidDataException& exception) {
      const std::string message = exception.what();
      EXPECT_EQ(message.find("Mustermann"), std::string::npos) << message;
      EXPECT_EQ(message.find("4711"), std::string::npos) << message;
      EXPECT_NE(message.find(fieldPath), std::string::npos) << message;
    }
  }
}

TEST(ConverterTest, ConvertFromJsonMaxSizeTest) {
  // a reader of JSON from sources it does not control can limit its size; a larger string is rejected before it is parsed
  for (const auto& json : {compressedEcgJson(), Converter::convertToJson(TestData::compressedEcgData(), DataForm::Decompressed)}) {
    EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(json, {json.size()}), TestData::compressedEcgData()));
    try {
      (void)Converter::convertFromJson(json, {json.size() - 1});
      ADD_FAILURE() << "no exception";
    } catch (const InvalidDataException& exception) {
      EXPECT_NE(std::string(exception.what()).find("larger than the maximum of " + std::to_string(json.size() - 1) + " bytes"), std::string::npos);
    }
  }
  // the limit is checked before parsing, so also JSON that is not valid is rejected because of its size
  EXPECT_THROW((void)Converter::convertFromJson("{nope", {3}), InvalidDataException);
}

TEST(ConverterTest, ConvertFromJsonMalformedMetadataTest) {
  // metadata fields of the wrong type are rejected when reading
  const std::vector<Json> malformedMetadata = {
      {{"timezoneOffsetMin", "abc"}}, {{"timezoneOffsetMin", 1.5}}, {{"device", 5}}, {{"device", {{"name", 5}}}}, {{"device", {{"firmwareVersion", "1.0"}}}}, {{"pcoreVersion", {{"major", -1}}}},
  };
  for (const auto& metadata : malformedMetadata) {
    const Json decompressedJson = {{"metadata", metadata}, {"timestamps", {10, 20, 30}}, {"sensors", {ECG_SENSOR_JSON}}};
    auto compressedJson = Json::parse(compressedEcgJson());
    compressedJson["metadata"] = metadata;
    EXPECT_THROW((void)Converter::convertFromJson(decompressedJson.dump()), InvalidDataException) << metadata;
    EXPECT_THROW((void)Converter::convertFromJson(compressedJson.dump()), InvalidDataException) << metadata;
  }
}

TEST(ConverterTest, ConvertFromCompressedJsonWrongFieldTypeTest) {
  const auto json = compressedEcgJson();
  auto parsedJson = Json::parse(json);
  // every sensor is checked, also the last of many
  Json sensors = Json::array();
  for (int i = 0; i < 20; i++) {
    sensors.push_back(parsedJson["sensors"][0]);
  }
  auto manySensors = parsedJson;
  manySensors["sensors"] = sensors;
  auto lastSensorWrong = manySensors;
  lastSensorWrong["sensors"][19]["electrocardiogram"] = {{"channel", "x"}};

  EXPECT_EQ(Converter::convertFromJson(manySensors.dump()).sensors_size(), 20);
  for (const auto& wrongJson : {replaced(json, "\"channel\":1", "\"channel\":\"x\""), replaced(json, "\"channel\":1", "\"channel\":-1"),
                                replaced(json, "\"electrocardiogram\":{", "\"accelerometer\":{\"type\":\"TYPE_X_COORDINATE\"},\"electrocardiogram\":{"),
                                replaced(json, "[\"1\",\"1\",\"1\"]", "[1.5,1,1]"), lastSensorWrong.dump()}) {
    EXPECT_THROW((void)Converter::convertFromJson(wrongJson), InvalidDataException) << wrongJson;
  }
}

TEST(ConverterTest, ConvertFromDecompressedJsonTwoSensorTypesTest) {
  // a sensor has exactly one sensor type and a photoplethysmograph exactly one light
  const Json twoSensorTypes = {{"timestamps", {10, 20, 30}},
                               {"sensors", {{{"valuesType", "intValuesContainer"}, {"values", {1, 2, 3}}, {"accelerometer", {{"type", "X_COORDINATE"}}}, {"electrocardiogram", {{"channel", 1}}}}}}};
  const Json twoLights = {{"timestamps", {10, 20, 30}},
                          {"sensors", {{{"valuesType", "intValuesContainer"}, {"values", {1, 2, 3}}, {"photoplethysmograph", {{"color", "GREEN"}, {"wavelengthNm", 530}}}}}}};
  EXPECT_THROW((void)Converter::convertFromJson(twoSensorTypes.dump()), InvalidDataException);
  EXPECT_THROW((void)Converter::convertFromJson(twoLights.dump()), InvalidDataException);
}

TEST(ConverterTest, ConvertFromDecompressedJsonWrongIntegerTest) {
  // C++-specific: integers of the decompressed form must fit into the types of this library
  const auto sensorJson = [](const Json& values, const Json& channel) { return Json{{"valuesType", "intValuesContainer"}, {"values", values}, {"electrocardiogram", {{"channel", channel}}}}; };
  const std::vector<Json> wrongJsons = {
      {{"timestamps", {10, 20.5, 30}}, {"sensors", {sensorJson({1, 2, 3}, 1)}}},        {{"timestamps", {10, 20, 30}}, {"sensors", {sensorJson({1, 2.5, 3}, 1)}}},
      {{"timestamps", {10, 20, 30}}, {"sensors", {sensorJson({1, 2, 3}, -1)}}},         {{"timestamps", {10, 20, 30}}, {"sensors", {sensorJson({1, 2, 3}, 1.5)}}},
      {{"timestamps", {10, 20, 30}}, {"sensors", {sensorJson({1, 2, 3}, 4294967296)}}}, {{"timestamps", {10, 20}}, {"sensors", {sensorJson({uint64_t{9223372036854775808u}, 0}, 1)}}},
  };
  for (const auto& json : wrongJsons) {
    EXPECT_THROW((void)Converter::convertFromJson(json.dump()), WrongValueException) << json;
  }
}

TEST(ConverterTest, ConvertFromDecompressedJsonIntegralDecimalsTest) {
  // integers written with a decimal point or an exponent, as JSON of other tools often does, are read as in pcore_ts
  const auto json = [](const std::string& timestamps, const std::string& values, const std::string& channel, const std::string& wavelength) {
    return "{\"timestamps\":" + timestamps + ",\"sensors\":[{\"valuesType\":\"intValuesContainer\",\"values\":" + values + ",\"electrocardiogram\":{\"channel\":" + channel +
           "}},{\"valuesType\":\"intValuesContainer\",\"values\":[1,2],\"photoplethysmograph\":{\"wavelengthNm\":" + wavelength + ",\"channel\":0}}]}";
  };
  const auto expectedPb = Converter::convertFromJson(json("[10,20]", "[-1,2]", "1", "530"));

  for (const auto& decimalJson : {json("[10.0,20.0]", "[-1.0,2.0]", "1.0", "530.0"), json("[1e1,2E1]", "[-1e0,0.2e1]", "1e0", "5.3e2"), json("[10.000,20]", "[-1,2]", "1", "530")}) {
    EXPECT_TRUE(MessageDifferencer::Equals(Converter::convertFromJson(decimalJson), expectedPb)) << decimalJson;
  }
  // 2^53 is the last integer that every double holds exactly
  const auto largest = DataDecompressor::decompress(Converter::convertFromJson(json("[9007199254740982,9007199254740992.0]", "[9007199254740992.0,-9007199254740992.0]", "1", "530")));
  EXPECT_EQ(largest.timestamps[1], int64_t{1} << 53);
  EXPECT_EQ(std::get<IntValues>(*largest.sensors[0].values), (IntValues{int64_t{1} << 53, -(int64_t{1} << 53)}));

  const std::vector<std::string> wrongJsons = {
      json("[10.5,20]", "[1,2]", "1", "530"),                                                                                                          // not an integer
      json("[10,20]", "[1,2]", "1.5", "530"),          json("[10,20]", "[1,2]", "1", "530.5"),  json("[10,9007199254740994.0]", "[1,2]", "1", "530"),  // beyond 2^53, where a double would not be exact
      json("[10,1e300]", "[1,2]", "1", "530"),         json("[10,20]", "[1,2]", "-1.0", "530"),                                                        // not an unsigned 32-bit integer
      json("[10,20]", "[1,2]", "4294967296.0", "530"),
  };
  for (const auto& wrongJson : wrongJsons) {
    EXPECT_THROW((void)Converter::convertFromJson(wrongJson), WrongValueException) << wrongJson;
  }
}

TEST(ConverterTest, Int64LimitsTest) {
  // C++-specific: unlike pcore_ts, which is limited to ±(2^53 - 1), 64-bit integers are read exactly
  const Json decompressedJson = {{"timestamps", {9007199254740992, 9007199254740993}},
                                 {"sensors", {{{"valuesType", "intValuesContainer"}, {"values", {INT64_MAX, 0}}, {"electrocardiogram", {{"channel", 1}}}}}}};
  const auto dataPb = Converter::convertFromJson(decompressedJson.dump());
  EXPECT_EQ(dataPb.compressed_timestamps_container().first_unix_timestamp_ms(), 9007199254740992u);
  EXPECT_EQ(Json::parse(Converter::convertToJson(dataPb, DataForm::Decompressed))["sensors"][0]["values"], (Json{INT64_MAX, 0}));

  // the cumulative sum does not fit into int64
  const auto overflowJson = replaced(compressedEcgJson(), "[\"1\",\"1\",\"1\"]", "[\"9223372036854775807\",\"1\",\"1\"]");
  EXPECT_THROW((void)Converter::convertFromJson(overflowJson), WrongValueException);
  // beyond 64 bit or no integer at all, which the protobuf JSON parser rejects
  EXPECT_THROW((void)Converter::convertFromJson(replaced(compressedEcgJson(), "[\"1\",\"1\",\"1\"]", "[\"99999999999999999999999999\",\"1\",\"1\"]")), InvalidDataException);
  EXPECT_THROW((void)Converter::convertFromJson(replaced(compressedEcgJson(), "[\"1\",\"1\",\"1\"]", "[\"abc\",\"1\",\"1\"]")), InvalidDataException);
}
