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

#include <google/protobuf/util/message_differencer.h>
#include <gtest/gtest.h>
#include <string>
#include "compressor/DataCompressor.h"
#include "decompressor/DataDecompressor.h"
#include "spec/SpecTestCase.h"
#include "tools/file/PcoreFile.h"

using namespace PCore;
using namespace SpecTest;
using google::protobuf::util::MessageDifferencer;

/*
 * unittest/compression/compressionData.json: the result must hold the compressed timestamps and the same sensors in the
 * same order, each with the same sensor type including all of its fields and with the expected values. A timezone offset
 * that is not listed is not compared, nor is the rest of the metadata.
 */
class CompressData : public SpecTestFixture {};

TEST_P(CompressData, Spec) {
  const auto& testCase = GetParam();
  const auto dataPb = DataCompressor::compress(toData(testCase.input));

  const auto expectedPb = toDataPb(*testCase.expected);
  EXPECT_TRUE(MessageDifferencer::Equals(dataPb.compressed_timestamps_container(), expectedPb.compressed_timestamps_container()))
      << "actual: " << dataPb.compressed_timestamps_container().ShortDebugString() << "\nexpected: " << expectedPb.compressed_timestamps_container().ShortDebugString();
  ASSERT_EQ(dataPb.sensors_size(), expectedPb.sensors_size());
  for (int i = 0; i < dataPb.sensors_size(); i++) {
    EXPECT_TRUE(MessageDifferencer::Equals(dataPb.sensors(i), expectedPb.sensors(i)))
        << "sensor " << i << "\nactual: " << dataPb.sensors(i).ShortDebugString() << "\nexpected: " << expectedPb.sensors(i).ShortDebugString();
  }
  if (testCase.expected->contains("timezone_offset_min")) {
    EXPECT_EQ(dataPb.metadata().timezone_offset_min(), expectedPb.metadata().timezone_offset_min());
  }
}

INSTANTIATE_TEST_SUITE_P(Spec, CompressData, testing::ValuesIn(load("compression/compressionData.json", "compress_data")), testName);

/*
 * unittest/decompression/decompressionData.json, compared as described for compressionData.json. In addition, the versions are
 * compared where "expected" lists them: decompressing passes the versions of the data on unchanged, null means not set.
 */
class DecompressData : public SpecTestFixture {};

namespace {
  // Compares decompressed data with the "expected" of a data test or file test
  void expectDecompressedData(const Data& data, const nlohmann::json& expected) {
    const auto expectedData = toData(expected);
    EXPECT_EQ(data.timestamps, expectedData.timestamps);
    ASSERT_EQ(data.sensors.size(), expectedData.sensors.size());
    for (size_t i = 0; i < data.sensors.size(); i++) {
      EXPECT_TRUE(data.sensors[i] == expectedData.sensors[i]) << "sensor " << i;
    }
    if (expected.contains("timezone_offset_min")) {
      ASSERT_TRUE(data.metadata.has_value());
      EXPECT_EQ(data.metadata->timezoneOffsetInMin, expectedData.metadata->timezoneOffsetInMin);
    }
    if (listsVersion(expected, "pcore_version")) {
      EXPECT_EQ(data.metadata.has_value() ? data.metadata->pcoreVersion : std::nullopt, toVersion(expected, "pcore_version"));
    }
    if (listsVersion(expected, "min_reader_version")) {
      EXPECT_EQ(data.metadata.has_value() ? data.metadata->minReaderVersion : std::nullopt, toVersion(expected, "min_reader_version"));
    }
  }
}  // namespace

TEST_P(DecompressData, Spec) {
  const auto& testCase = GetParam();
  expectDecompressedData(DataDecompressor::decompress(toDataPb(testCase.input)), *testCase.expected);
}

INSTANTIATE_TEST_SUITE_P(Spec, DecompressData, testing::ValuesIn(load("decompression/decompressionData.json", "decompress_data")), testName);

/*
 * unittest/decompression/decompressionFiles.json: a binary *.pcore file of unittest/files/ is read with all rules for reading
 * (PcoreFile::readPcoreBinary) and decompressed; the result is compared as in the data tests, or the expected error is thrown.
 */
class ReadFile : public SpecTestFixture {};

TEST_P(ReadFile, Spec) {
  const auto& testCase = GetParam();
  const auto path = std::string(PCORE_SPEC_UNITTEST_DIR) + "/" + testCase.input.at("file").get<std::string>();
  if (testCase.expectedError.has_value()) {
    expectError(*testCase.expectedError, [&path] { (void)DataDecompressor::decompress(PcoreFile::readPcoreBinary(path)); });
    return;
  }
  expectDecompressedData(DataDecompressor::decompress(PcoreFile::readPcoreBinary(path)), *testCase.expected);
}

INSTANTIATE_TEST_SUITE_P(Spec, ReadFile, testing::ValuesIn(load("decompression/decompressionFiles.json", "read_file")), testName);

// unittest/validation/dataValidation.json, operation compress_data
class CompressDataValidation : public SpecTestFixture {};

TEST_P(CompressDataValidation, Spec) {
  const auto& testCase = GetParam();
  const auto data = toData(testCase.input);
  expectError(*testCase.expectedError, [&data] { (void)DataCompressor::compress(data); });
}

INSTANTIATE_TEST_SUITE_P(Spec, CompressDataValidation, testing::ValuesIn(load("validation/dataValidation.json", "compress_data")), testName);

// unittest/validation/dataValidation.json, operation decompress_data
class DecompressDataValidation : public SpecTestFixture {};

TEST_P(DecompressDataValidation, Spec) {
  const auto& testCase = GetParam();
  const auto dataPb = toDataPb(testCase.input);
  expectError(*testCase.expectedError, [&dataPb] { (void)DataDecompressor::decompress(dataPb); });
}

INSTANTIATE_TEST_SUITE_P(Spec, DecompressDataValidation, testing::ValuesIn(load("validation/dataValidation.json", "decompress_data")), testName);
