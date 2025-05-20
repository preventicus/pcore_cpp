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
#include "PcoreInspector.h"


using ::testing::ElementsAre;

TEST(PcoreInspectorTest, GetFirstUnixTimestampEmptyTest) {
  DataPb dataPb;
  EXPECT_EQ( PcoreInspector::getFirstUnixTimestamp(dataPb), 0);
}

TEST(PcoreInspectorTest, GetFirstUnixTimestampTest) {
  DataPb dataPb;
  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->set_first_unix_timestamp_ms(1000);
  EXPECT_EQ( PcoreInspector::getFirstUnixTimestamp(dataPb), 1000);
}

TEST(PcoreInspectorTest, GetLastUnixTimestampEmptyTest) {
  DataPb dataPb;
  EXPECT_EQ( PcoreInspector::getLastUnixTimestamp(dataPb), 0);
}

TEST(PcoreInspectorTest, GetLastUnixTimestampTest) {
  DataPb dataPb;
  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->set_first_unix_timestamp_ms(1000);
  timestamps->add_sections_sizes(4);
  timestamps->add_sections_sizes(2);
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(50);
  timestamps->add_inner_sections_durations_ms(10);
  timestamps->add_inner_sections_durations_ms(20);
  EXPECT_EQ( PcoreInspector::getLastUnixTimestamp(dataPb), 1070);
}

TEST(PcoreInspectorTest, GetLastUnixTimestampTest2) {
  DataPb dataPb;
  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->set_first_unix_timestamp_ms(1000);
  timestamps->add_sections_sizes(4);
  timestamps->add_sections_sizes(1);
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(50);
  timestamps->add_inner_sections_durations_ms(10);
  timestamps->add_inner_sections_durations_ms(0);
  EXPECT_EQ( PcoreInspector::getLastUnixTimestamp(dataPb), 1050);
}

TEST(PcoreInspectorTest, GetLastUnixTimestampTest3) {
  DataPb dataPb;
  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->set_first_unix_timestamp_ms(1000);
  timestamps->add_sections_sizes(4);
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_inner_sections_durations_ms(10);
  EXPECT_EQ( PcoreInspector::getLastUnixTimestamp(dataPb), 1030);
}

TEST(PcoreInspectorTest, GetNumberOfSectionsEmptyTest) {
  DataPb dataPb;
  EXPECT_EQ( PcoreInspector::getNumberOfSections(dataPb), 0);
}

TEST(PcoreInspectorTest, GetNumberOfSectionsTest) {
  DataPb dataPb;
  auto* timestamps = dataPb.mutable_compressed_timestamps_container();
  timestamps->set_first_unix_timestamp_ms(1000);
  timestamps->add_sections_sizes(4);
  timestamps->add_sections_sizes(1);
  timestamps->add_sections_sizes(5);
  timestamps->add_outer_sections_durations_ms(0);
  timestamps->add_outer_sections_durations_ms(50);
  timestamps->add_outer_sections_durations_ms(50);
  timestamps->add_inner_sections_durations_ms(10);
  timestamps->add_inner_sections_durations_ms(20);
  timestamps->add_inner_sections_durations_ms(0);
  EXPECT_EQ( PcoreInspector::getNumberOfSections(dataPb), 3);
}

TEST(PcoreInspectorTest, GetNumberOfElementsEmptyTest) {
  DataPb dataPb;
  EXPECT_EQ( PcoreInspector::getNumberOfElements(dataPb), 0);
}

TEST(PcoreInspectorTest, GetNumberOfElementsOverIntValuesTest) {
  DataPb dataPb;
  auto* sensor = dataPb.add_sensors();
  sensor->mutable_int_values_container()->add_values(1);
  sensor->mutable_int_values_container()->add_values(2);
  sensor->mutable_int_values_container()->add_values(3);
  EXPECT_EQ( PcoreInspector::getNumberOfElements(dataPb), 3);
}

TEST(PcoreInspectorTest, GetNumberOfElementsOverDoubleValuesTest) {
  DataPb dataPb;
  auto* sensor = dataPb.add_sensors();
  sensor->mutable_double_values_container()->add_values(1.4);
  sensor->mutable_double_values_container()->add_values(2.2);
  sensor->mutable_double_values_container()->add_values(3.7);
  EXPECT_EQ( PcoreInspector::getNumberOfElements(dataPb), 3);
}