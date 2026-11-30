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
#include "compressor/SensorCompressor.h"
#include "decompressor/SensorDecompressor.h"
#include "spec/SpecTestCase.h"

using namespace PCore;
using namespace SpecTest;

// unittest/compression/compressionValues.json
class CompressIntValues : public testing::TestWithParam<SpecTestCase> {};

TEST_P(CompressIntValues, Spec) {
  const auto& testCase = GetParam();
  const auto compressedValues = SensorCompressor::compressIntValues(testCase.input.at("values").get<IntValues>());
  EXPECT_EQ(compressedValues, testCase.expected->at("compressed_values").get<IntValues>());
}

INSTANTIATE_TEST_SUITE_P(Spec, CompressIntValues, testing::ValuesIn(load("compression/compressionValues.json", "compress_int_values")), testName);

class CompressDoubleValues : public testing::TestWithParam<SpecTestCase> {};

TEST_P(CompressDoubleValues, Spec) {
  const auto& testCase = GetParam();
  const auto compressedValues = SensorCompressor::compressDoubleValues(testCase.input.at("values").get<DoubleValues>());
  EXPECT_EQ(compressedValues, testCase.expected->at("compressed_values").get<DoubleValues>());
}

INSTANTIATE_TEST_SUITE_P(Spec, CompressDoubleValues, testing::ValuesIn(load("compression/compressionValues.json", "compress_double_values")), testName);

// unittest/decompression/decompressionValues.json
class DecompressIntValues : public testing::TestWithParam<SpecTestCase> {};

TEST_P(DecompressIntValues, Spec) {
  const auto& testCase = GetParam();
  const auto values = SensorDecompressor::decompressIntValues(testCase.input.at("compressed_values").get<IntValues>());
  EXPECT_EQ(values, testCase.expected->at("decompressed_values").get<IntValues>());
}

INSTANTIATE_TEST_SUITE_P(Spec, DecompressIntValues, testing::ValuesIn(load("decompression/decompressionValues.json", "decompress_int_values")), testName);

class DecompressDoubleValues : public testing::TestWithParam<SpecTestCase> {};

TEST_P(DecompressDoubleValues, Spec) {
  const auto& testCase = GetParam();
  const auto values = SensorDecompressor::decompressDoubleValues(testCase.input.at("compressed_values").get<DoubleValues>());
  EXPECT_EQ(values, testCase.expected->at("decompressed_values").get<DoubleValues>());
}

INSTANTIATE_TEST_SUITE_P(Spec, DecompressDoubleValues, testing::ValuesIn(load("decompression/decompressionValues.json", "decompress_double_values")), testName);
