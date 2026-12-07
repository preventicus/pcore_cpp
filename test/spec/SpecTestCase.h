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

#ifndef PCORE_CPP_SPECTESTCASE_H
#define PCORE_CPP_SPECTESTCASE_H

#include <gtest/gtest.h>
#include <functional>
#include <nlohmann/json.hpp>
#include <optional>
#include <ostream>
#include <string>
#include <vector>
#include "ProtobufDefinitions.h"
#include "models/Data.h"

/*
 * Reads the language-neutral test cases of the pcore specification (the JSON files below unittest/ of the tag in .pcore-version)
 * and converts their inputs and expected values into the types of this library. The format is described in the section
 * "Test Specifications" of the README of the specification.
 */
namespace SpecTest {
  struct SpecTestCase {
    std::string file;
    std::string name;
    std::string operation;
    std::string purpose;
    nlohmann::json input;
    // set if the test case has "expected"
    std::optional<nlohmann::json> expected;
    // set if the test case has "expected_error"; holds std::nullopt for "expected_error": null
    std::optional<std::optional<std::string>> expectedError;
    // set instead of all other fields if the spec file could not be loaded (see load)
    std::string loadError;
  };

  /*
   * Base class of the parametrized spec tests. A test case that stands for a spec file that could not be loaded fails here,
   * before the test body runs.
   */
  class SpecTestFixture : public testing::TestWithParam<SpecTestCase> {
   protected:
    void SetUp() override {
      if (!GetParam().loadError.empty()) {
        GTEST_FAIL() << GetParam().loadError;
      }
    }
  };

  // gtest prints the parameters of failed tests with this function
  void PrintTo(const SpecTestCase& testCase, std::ostream* os);

  // Returns the test cases of a spec file (relative to unittest/, e.g. "compression/compressionTimestamps.json") with the given operation.
  // It runs before main (in INSTANTIATE_TEST_SUITE_P), where an exception would end the program without any test result. If the
  // file cannot be loaded or holds no such test case, it therefore returns a single test case "LoadError" with loadError set,
  // which fails as a normal test with this message.
  std::vector<SpecTestCase> load(const std::string& file, const std::string& operation);

  // Test name for INSTANTIATE_TEST_SUITE_P: the name of the spec test case
  std::string testName(const testing::TestParamInfo<SpecTestCase>& info);

  // Converts an input or expected value of compress_data (unix_timestamps, sensors, timezone_offset_min, versions) into decompressed data
  PCore::Data toData(const nlohmann::json& json);

  // Converts an input or expected value of decompress_data (compressed timestamps, sensors, timezone_offset_min, versions) into compressed data
  PCore::DataPb toDataPb(const nlohmann::json& json);

  // Whether a version ("pcore_version" or "min_reader_version") is listed, as version, as offset or as null
  bool listsVersion(const nlohmann::json& json, const std::string& key);

  // Returns a version of an input or expected value, given as version or as offset to PcoreVersion; std::nullopt if it is null or not listed
  std::optional<PCore::Version> toVersion(const nlohmann::json& json, const std::string& key);

  // Runs an operation and checks the expected error: the name of the exception or null for no exception
  void expectError(const std::optional<std::string>& expectedError, const std::function<void()>& operation);
}  // namespace SpecTest

#endif  // PCORE_CPP_SPECTESTCASE_H
