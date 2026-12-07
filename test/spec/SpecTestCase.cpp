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

#include "spec/SpecTestCase.h"
#include <google/protobuf/util/json_util.h>
#include <gtest/gtest.h>
#include <stdexcept>
#include "Exceptions.h"
#include "PcoreVersion.h"
#include "decompressor/SensorDecompressor.h"
#include "tools/file/PcoreFile.h"

using namespace PCore;
using Json = nlohmann::json;

namespace SpecTest {
  namespace {
    const std::vector<std::string> SENSOR_TYPE_KEYS = {"photoplethysmograph", "accelerometer", "electrocardiogram"};

    // A sensor of the test format: its sensor type (as protobuf message, may be unset) and its values
    struct SpecSensor {
      SensorPb typePb;
      Values values;
    };

    // Reads the sensor type of an entry of "sensors", given in the protobuf JSON mapping, with the protobuf JSON parser
    SensorPb parseSensorType(const Json& entry) {
      Json typeJson = Json::object();
      for (const auto& key : SENSOR_TYPE_KEYS) {
        if (entry.contains(key)) {
          typeJson[key] = entry[key];
        }
      }
      SensorPb sensorPb;
      const auto status = google::protobuf::util::JsonStringToMessage(typeJson.dump(), &sensorPb);
      if (!status.ok()) {
        throw std::runtime_error("Sensor type of spec test case cannot be parsed: " + status.ToString());
      }
      return sensorPb;
    }

    Values parseValues(const Json& entry) {
      if (entry.contains("int_values")) {
        return entry["int_values"].get<IntValues>();
      }
      if (entry.contains("double_values")) {
        return entry["double_values"].get<DoubleValues>();
      }
      return std::nullopt;
    }

    /*
     * Returns the sensors of a test case: either listed explicitly with "sensors", or given as "int_values" / "double_values",
     * each describing one sensor with a type that is valid and unique within the test (here: an ECG with its own channel).
     */
    std::vector<SpecSensor> parseSensors(const Json& json) {
      std::vector<SpecSensor> sensors;
      if (json.contains("sensors")) {
        for (const auto& entry : json["sensors"]) {
          sensors.push_back({parseSensorType(entry), parseValues(entry)});
        }
        return sensors;
      }
      Channel channel = 0;
      for (const auto* key : {"int_values", "double_values"}) {
        if (json.contains(key)) {
          SpecSensor sensor;
          sensor.typePb.mutable_electrocardiogram()->set_channel(channel++);
          sensor.values = parseValues({{key, json[key]}});
          sensors.push_back(sensor);
        }
      }
      return sensors;
    }

    Version parseVersionNumbers(const Json& json) {
      return Version{json.at("major").get<VersionMajor>(), json.at("minor").get<VersionMinor>(), json.at("patch").get<VersionPatch>()};
    }

    /*
     * Returns a version of the metadata of an input: given as the version itself (key, e.g. "pcore_version") or as the distance
     * to the implemented version (key + "_offset"), whose numbers are added to the numbers of PcoreVersion.
     * std::nullopt if neither is given, or if the version is null (in "expected": the version must not be set).
     */
    std::optional<Version> parseVersion(const Json& json, const std::string& key) {
      if (json.contains(key) && !json[key].is_null()) {
        return parseVersionNumbers(json[key]);
      }
      if (json.contains(key + "_offset") && !json[key + "_offset"].is_null()) {
        const auto offset = parseVersionNumbers(json[key + "_offset"]);
        return Version{PcoreVersion::major + offset.major, PcoreVersion::minor + offset.minor, PcoreVersion::patch + offset.patch};
      }
      return std::nullopt;
    }

    // Whether an input has metadata: a timezone offset or one of the versions (null means "not set")
    bool hasMetadata(const Json& json) {
      for (const auto* key : {"timezone_offset_min", "pcore_version", "pcore_version_offset", "min_reader_version", "min_reader_version_offset"}) {
        if (json.contains(key) && !json[key].is_null()) {
          return true;
        }
      }
      return false;
    }

    void setVersionPb(VersionPb* versionPb, const Version& version) {
      versionPb->set_major(version.major);
      versionPb->set_minor(version.minor);
      versionPb->set_patch(version.patch);
    }
  }  // namespace

  void PrintTo(const SpecTestCase& testCase, std::ostream* os) {
    *os << testCase.file << ": " << testCase.name << " (" << testCase.purpose << ")";
  }

  std::vector<SpecTestCase> loadOrThrow(const std::string& file, const std::string& operation);

  std::vector<SpecTestCase> load(const std::string& file, const std::string& operation) {
    try {
      return loadOrThrow(file, operation);
    } catch (const std::exception& exception) {
      SpecTestCase loadErrorCase;
      loadErrorCase.file = file;
      loadErrorCase.name = "LoadError";
      loadErrorCase.operation = operation;
      loadErrorCase.loadError = "The spec test cases with operation " + operation + " cannot be loaded from " + std::string(PCORE_SPEC_UNITTEST_DIR) + "/" + file + ": " + exception.what();
      return {loadErrorCase};
    }
  }

  std::vector<SpecTestCase> loadOrThrow(const std::string& file, const std::string& operation) {
    const auto content = Json::parse(PcoreFile::readPcoreJson(std::string(PCORE_SPEC_UNITTEST_DIR) + "/" + file));
    std::vector<SpecTestCase> testCases;
    for (const auto& test : content.at("tests")) {
      if (test.at("operation") != operation) {
        continue;
      }
      SpecTestCase testCase;
      testCase.file = file;
      testCase.name = test.at("name");
      testCase.operation = operation;
      testCase.purpose = test.value("purpose", "");
      testCase.input = test.at("input");
      if (test.contains("expected")) {
        testCase.expected = test["expected"];
      }
      if (test.contains("expected_error")) {
        testCase.expectedError = test["expected_error"].is_null() ? std::optional<std::string>() : std::optional<std::string>(test["expected_error"].get<std::string>());
      }
      testCases.push_back(testCase);
    }
    if (testCases.empty()) {
      throw std::runtime_error("No spec test cases with operation " + operation + " in " + file);
    }
    return testCases;
  }

  std::string testName(const testing::TestParamInfo<SpecTestCase>& info) {
    return info.param.name;
  }

  bool listsVersion(const Json& json, const std::string& key) {
    return json.contains(key) || json.contains(key + "_offset");
  }

  std::optional<Version> toVersion(const Json& json, const std::string& key) {
    return parseVersion(json, key);
  }

  Data toData(const Json& json) {
    Data data;
    if (hasMetadata(json)) {
      Metadata metadata;
      metadata.timezoneOffsetInMin = json.value("timezone_offset_min", TimezoneOffset{0});
      metadata.pcoreVersion = parseVersion(json, "pcore_version");
      metadata.minReaderVersion = parseVersion(json, "min_reader_version");
      data.metadata = metadata;
    }
    if (json.contains("unix_timestamps")) {
      data.timestamps = json["unix_timestamps"].get<UnixTimestamps>();
    }
    for (const auto& specSensor : parseSensors(json)) {
      data.sensors.push_back({specSensor.values, SensorDecompressor::decompressType(specSensor.typePb)});
    }
    return data;
  }

  DataPb toDataPb(const Json& json) {
    DataPb dataPb;
    if (hasMetadata(json)) {
      auto* metadataPb = dataPb.mutable_metadata();
      metadataPb->set_timezone_offset_min(json.value("timezone_offset_min", int32_t{0}));
      if (const auto pcoreVersion = parseVersion(json, "pcore_version")) {
        setVersionPb(metadataPb->mutable_pcore_version(), *pcoreVersion);
      }
      if (const auto minReaderVersion = parseVersion(json, "min_reader_version")) {
        setVersionPb(metadataPb->mutable_min_reader_version(), *minReaderVersion);
      }
    }
    const bool hasContainer =
        json.contains("first_unix_timestamp_ms") || json.contains("sections_sizes") || json.contains("inner_sections_durations_ms") || json.contains("outer_sections_durations_ms");
    if (hasContainer) {
      auto* containerPb = dataPb.mutable_compressed_timestamps_container();
      containerPb->set_first_unix_timestamp_ms(json.value("first_unix_timestamp_ms", uint64_t{0}));
      for (const auto value : json.value("outer_sections_durations_ms", std::vector<uint32_t>{})) {
        containerPb->add_outer_sections_durations_ms(value);
      }
      for (const auto value : json.value("inner_sections_durations_ms", std::vector<uint32_t>{})) {
        containerPb->add_inner_sections_durations_ms(value);
      }
      for (const auto value : json.value("sections_sizes", std::vector<uint32_t>{})) {
        containerPb->add_sections_sizes(value);
      }
    }
    for (const auto& specSensor : parseSensors(json)) {
      auto* sensorPb = dataPb.add_sensors();
      sensorPb->CopyFrom(specSensor.typePb);
      if (holds<IntValues>(specSensor.values)) {
        const auto& values = std::get<IntValues>(*specSensor.values);
        sensorPb->mutable_int_values_container()->mutable_values()->Add(values.begin(), values.end());
      }
      if (holds<DoubleValues>(specSensor.values)) {
        const auto& values = std::get<DoubleValues>(*specSensor.values);
        sensorPb->mutable_double_values_container()->mutable_values()->Add(values.begin(), values.end());
      }
    }
    return dataPb;
  }

  void expectError(const std::optional<std::string>& expectedError, const std::function<void()>& operation) {
    if (!expectedError.has_value()) {
      EXPECT_NO_THROW(operation());
    } else if (*expectedError == "InvalidDataException") {
      EXPECT_THROW(operation(), InvalidDataException);
    } else if (*expectedError == "WrongValueException") {
      EXPECT_THROW(operation(), WrongValueException);
    } else if (*expectedError == "UnsupportedVersionException") {
      EXPECT_THROW(operation(), UnsupportedVersionException);
    } else {
      FAIL() << "Unknown expected_error: " << *expectedError;
    }
  }
}  // namespace SpecTest
