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
#include "compressor/TimestampsCompressor.h"
#include "decompressor/TimestampsDecompressor.h"
#include "spec/SpecTestCase.h"

using namespace PCore;
using namespace SpecTest;
using google::protobuf::util::MessageDifferencer;

// unittest/compression/compressionTimestamps.json
class CompressTimestamps : public testing::TestWithParam<SpecTestCase> {};

TEST_P(CompressTimestamps, Spec) {
  const auto& testCase = GetParam();
  const auto unixTimestamps = testCase.input.at("unix_timestamps").get<UnixTimestamps>();

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  TimestampsCompressor::compress(&compressedTimestampsContainerPb, unixTimestamps);

  const auto expectedPb = toDataPb(*testCase.expected).compressed_timestamps_container();
  EXPECT_TRUE(MessageDifferencer::Equals(compressedTimestampsContainerPb, expectedPb))
      << "actual: " << compressedTimestampsContainerPb.ShortDebugString() << "\nexpected: " << expectedPb.ShortDebugString();
}

INSTANTIATE_TEST_SUITE_P(Spec, CompressTimestamps, testing::ValuesIn(load("compression/compressionTimestamps.json", "compress_timestamps")), testName);

// unittest/decompression/decompressionTimestamps.json
class DecompressTimestamps : public testing::TestWithParam<SpecTestCase> {};

TEST_P(DecompressTimestamps, Spec) {
  const auto& testCase = GetParam();
  const auto dataPb = toDataPb(testCase.input);

  const auto unixTimestamps = TimestampsDecompressor::decompress(dataPb.compressed_timestamps_container());

  EXPECT_EQ(unixTimestamps, testCase.expected->at("unix_timestamps").get<UnixTimestamps>());
}

INSTANTIATE_TEST_SUITE_P(Spec, DecompressTimestamps, testing::ValuesIn(load("decompression/decompressionTimestamps.json", "decompress_timestamps")), testName);
