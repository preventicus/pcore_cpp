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
// Empty
TEST(PcoreEditorTest, SplitEmptyTest) {
  PCore::DataPb dataPb;
  auto dataPbs = PcoreEditor::split(dataPb, 100);
  EXPECT_EQ(dataPbs.size(), 0);
}


// One Timestamp
TEST(PcoreEditorTest, SplitFileWithOneTimestampSplitBeforTest) {
  DataPb dataPb;
  build(&dataPb, {200}, IntValues {1});
  auto dataPbs = PcoreEditor::split(dataPb, 100);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

TEST(PcoreEditorTest, SplitFileWithOneTimestampSplitExactTest) {
  DataPb dataPb;
  build(&dataPb, {200}, IntValues {1});
  auto dataPbs = PcoreEditor::split(dataPb, 200);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

TEST(PcoreEditorTest, SplitFileWithOneTimestampSplitAfterTest) {
  DataPb dataPb;
  build(&dataPb, {200}, IntValues {1});
  auto dataPbs = PcoreEditor::split(dataPb, 300);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

// One Section
TEST(PcoreEditorTest, SplitFileWithManyTimestampSplitBeforeTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  auto dataPbs = PcoreEditor::split(dataPb, 900);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

TEST(PcoreEditorTest, SplitFileWithManyTimestampSplitExactFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  auto dataPbs = PcoreEditor::split(dataPb, 1000);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

TEST(PcoreEditorTest, SplitFileWithManyTimestampSplitFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  auto dataPbs = PcoreEditor::split(dataPb, 1050);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000}, IntValues {1});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1100,1200,1300}, IntValues {2,3,4});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithManyTimestampSplitMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  auto dataPbs = PcoreEditor::split(dataPb, 1150);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000, 1100}, IntValues {1,2});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1200,1300}, IntValues {3,4});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithManyTimestampSplitExactMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  auto dataPbs = PcoreEditor::split(dataPb, 1200);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000, 1100}, IntValues {1,2});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1200,1300}, IntValues {3,4});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithManyTimestampSplitLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  auto dataPbs = PcoreEditor::split(dataPb, 1250);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000, 1100, 1200}, IntValues {1,2,3});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1300}, IntValues {4});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithManyTimestampSplitExactLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  auto dataPbs = PcoreEditor::split(dataPb, 1300);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000, 1100, 1200}, IntValues {1,2,3});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1300}, IntValues {4});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithManyTimestampSplitAfterTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  auto dataPbs = PcoreEditor::split(dataPb, 1400);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

// Two Section

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitBeforeTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 900);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitFirstExactFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1000);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitFirstFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1050);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000}, IntValues {1});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1100,1200,1300, 1500,1600,1700,1800}, IntValues {2,3,4,5,6,7,8});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitFirstExactMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1200);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100}, IntValues {1,2});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1200,1300, 1500,1600,1700,1800}, IntValues {3,4,5,6,7,8});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitFirstLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1250);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200}, IntValues {1,2,3});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1300, 1500,1600,1700,1800}, IntValues {4,5,6,7,8});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitFirstExactLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1300);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200}, IntValues {1,2,3});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1300, 1500,1600,1700,1800}, IntValues {4,5,6,7,8});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1400);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1500,1600,1700,1800}, IntValues {5,6,7,8});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitLastExactFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1500);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1500,1600,1700,1800}, IntValues {5,6,7,8});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitLastFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1550);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500}, IntValues {1,2,3,4,5});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1600,1700,1800}, IntValues {6,7,8});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitLastMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1650);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600}, IntValues {1,2,3,4,5,6});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1700,1800}, IntValues {7,8});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitLastExactMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1700);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600}, IntValues {1,2,3,4,5,6});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1700,1800}, IntValues {7,8});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitLastLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1750);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600,1700}, IntValues {1,2,3,4,5,6,7});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1800}, IntValues {8});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitLastExactLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1800);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

TEST(PcoreEditorTest, SplitFileWithTwoSectionSplitLastAfterTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800}, IntValues {1,2,3,4, 5,6,7,8});
  auto dataPbs = PcoreEditor::split(dataPb, 1850);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

// Three Sections
TEST(PcoreEditorTest, SplitFileWithThreeSectionBeforeTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 900);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitFirstExactFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1000);

  EXPECT_EQ(dataPbs.size(), 1);
  EXPECT_TRUE(dataPbs[0] == dataPb);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitFirstFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1050);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000}, IntValues {1});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {2,3,4, 5,6,7,8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitFirstMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1150);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100}, IntValues {1,2});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {3,4, 5,6,7,8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitFirstExactMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1200);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100}, IntValues {1,2});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {3,4, 5,6,7,8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitFirstLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1250);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200}, IntValues {1,2,3});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {4, 5,6,7,8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitFirstExactLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1300);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200}, IntValues {1,2,3});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {4, 5,6,7,8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitFirstToMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1400);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {5,6,7,8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitMiddleExactFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1500);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300}, IntValues {1,2,3,4});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {5,6,7,8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitMiddleFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1550);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500}, IntValues {1,2,3,4,5});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1600,1700,1800, 2000,2100,2200,2300}, IntValues {6,7,8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitMiddleMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1650);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600}, IntValues {1,2,3,4,5,6});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1700,1800, 2000,2100,2200,2300}, IntValues {7,8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitMiddleExactMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1700);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600}, IntValues {1,2,3,4,5,6});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1700,1800, 2000,2100,2200,2300}, IntValues {7,8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitMiddleLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1750);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600,1700}, IntValues {1,2,3,4,5,6,7});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1800, 2000,2100,2200,2300}, IntValues {8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitMiddleExactLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1800);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600,1700}, IntValues {1,2,3,4,5,6,7});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {1800, 2000,2100,2200,2300}, IntValues {8, 9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitMiddleToLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 1900);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600,1700,1800}, IntValues {1,2,3,4,5,6,7,8});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {2000,2100,2200,2300}, IntValues {9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitLastExactFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 2000);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600,1700,1800}, IntValues {1,2,3,4,5,6,7,8});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {2000,2100,2200,2300}, IntValues {9,10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitLastFirstTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 2050);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600,1700,1800,2000}, IntValues {1,2,3,4,5,6,7,8,9});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {2100,2200,2300}, IntValues {10,11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitLastMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 2150);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600,1700,1800,2000,2100}, IntValues {1,2,3,4,5,6,7,8,9,10});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {2200,2300}, IntValues {11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitLastExactMiddleTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 2200);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600,1700,1800,2000,2100}, IntValues {1,2,3,4,5,6,7,8,9,10});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {2200,2300}, IntValues {11,12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitLastLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 2250);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600,1700,1800,2000,2100,2200}, IntValues {1,2,3,4,5,6,7,8,9,10,11});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {2300}, IntValues {12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitLastExactLastTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 2300);

  EXPECT_EQ(dataPbs.size(), 2);

  DataPb dataPbLeft;
  build(&dataPbLeft, {1000,1100,1200,1300,1500,1600,1700,1800,2000,2100,2200}, IntValues {1,2,3,4,5,6,7,8,9,10,11});
  EXPECT_TRUE(dataPbs[0] == dataPbLeft);

  DataPb dataPbRight;
  build(&dataPbRight, {2300}, IntValues {12});
  EXPECT_TRUE(dataPbs[1] == dataPbRight);
}

TEST(PcoreEditorTest, SplitFileWithThreeSectionSplitLastAfterTest) {
  DataPb dataPb;
  build(&dataPb, {1000,1100,1200,1300, 1500,1600,1700,1800, 2000,2100,2200,2300}, IntValues {1,2,3,4, 5,6,7,8, 9,10,11,12});
  auto dataPbs = PcoreEditor::split(dataPb, 2350);

  EXPECT_EQ(dataPbs.size(), 1);

  EXPECT_TRUE(dataPbs[0] == dataPb);
}