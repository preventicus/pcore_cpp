/*

Created by Steve Merschel 2025

Copyright © 2025 PREVENTICUS GmbH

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

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "PcoreEditor.h"
#include "util/util.h"

using ::testing::ElementsAre;

TEST(PcoreEditorTest, SplitEmptyTest) {
  PCore::DataPb dataPb;
  auto dataPbs = PcoreEditor::split(dataPb, 100);
  EXPECT_EQ(dataPbs.size(), 0);
}

TEST(PcoreEditorTest, SplitFileWithOneTimestampSplitBeforTest) {
  DataPb dataPb;
  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->set_first_unix_timestamp_ms(1000);
  auto dataPbs = PcoreEditor::split(dataPb, 100);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

TEST(PcoreEditorTest, SplitFileWithOneTimestampSplitAfterTest) {
  DataPb dataPb;
  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->set_first_unix_timestamp_ms(1000);
  auto dataPbs = PcoreEditor::split(dataPb, 1100);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}




//
//TEST(PcoreEditorTest, GetLastUnixTimestampEmptyTest) {
//  DataPb dataPb;
//  EXPECT_EQ( PcoreInspector::getLastUnixTimestamp(dataPb), 0);
//}
//
//TEST(PcoreEditorTest, GetLastUnixTimestampTest) {
//  DataPb dataPb;
//  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
//  timestamps->set_first_unix_timestamp_ms(1000);
//  timestamps->add_sections_sizes(4);
//  timestamps->add_sections_sizes(2);
//  timestamps->add_outer_sections_durations_ms(0);
//  timestamps->add_outer_sections_durations_ms(50);
//  timestamps->add_inner_sections_durations_ms(10);
//  timestamps->add_inner_sections_durations_ms(20);
//  EXPECT_EQ( PcoreInspector::getLastUnixTimestamp(dataPb), 1070);
//}

