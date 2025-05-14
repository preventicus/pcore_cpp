//
// Created by Steve Merschel on 05.05.25.
//

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "serializers/TimestampsSerializer.h"

using ::testing::ElementsAre;

TEST(UnixTimestampsCompressorTest, ZeroTimestampTest) {
  UnixTimestamps unixTimestamps = {};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb(); // todo überall new weg machen
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 0);
  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 0);
  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 0);
  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 0);

}

TEST(UnixTimestampsCompressorTest, OneTimestampTest) {
  // |
  UnixTimestamps unixTimestamps = {1};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 1);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(1));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 1);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(0));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 1);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0));

}

TEST(UnixTimestampsCompressorTest, OneSectionTest) {
  // ||||
  UnixTimestamps unixTimestamps = {1,2,3,4};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 1);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(4));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 1);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(1));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 1);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0));
}

TEST(UnixTimestampsCompressorTest, TwoSectionTest) {
  // |||| ||||
  UnixTimestamps unixTimestamps = {1,2,3,4,6,7,8,9};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 2);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(4, 4));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 2);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(1, 1));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 2);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0, 5));
}

TEST(UnixTimestampsCompressorTest, ThreeSectionTest) {
  // |||| |||| |||
  UnixTimestamps unixTimestamps = {1,2,3,4,6,7,8,9,11,12,13};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(4, 4, 3));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(1, 1, 1));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0, 5, 5));
}

TEST(UnixTimestampsCompressorTest, LastSingleTimestampSectionTest) {
  // |||| |
  UnixTimestamps unixTimestamps = {1,2,3,4,6};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 2);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(4, 1));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 2);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(1, 0));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 2);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0, 5));
}

TEST(UnixTimestampsCompressorTest, FirstSingleTimestampSectionTest) {
  // | ||||
  UnixTimestamps unixTimestamps = {1,3,4,5,6};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 2);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(2, 3));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 2);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(2, 1));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 2);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0, 3));
}

TEST(UnixTimestampsCompressorTest, ThreeSectionDifferentGapsWithSingleTimeStampTest) {
  // |||  |   |||
  UnixTimestamps unixTimestamps = {1,2,3,5,8,9,10};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(3, 2, 2));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(1, 3, 1));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0, 4, 4));
}


TEST(UnixTimestampsCompressorTest, ThreeSectionDifferentGapsTest) {
  // ||| |||   |||
  UnixTimestamps unixTimestamps = {1,2,3,5,6,7,10,11,12};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(3, 3, 3));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(1, 1, 1));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0, 4, 5));
}

TEST(UnixTimestampsCompressorTest, ThreeSectionDifferentBigGapsTest) {
  // |||| |   |       |  |  |
  UnixTimestamps unixTimestamps = {1,2,3,4, 6, 9, 20,24,28};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(4, 2, 3));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(1, 3, 4));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 3);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0, 5, 14));
}


TEST(UnixTimestampsCompressorTest, FourSectionTest) {
  // |||| |  |  |  ||||  |   |
  UnixTimestamps unixTimestamps = {1,2,3,4,6,9,12,14,15,16,20,25};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 4);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(4, 3, 3, 2));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 4);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(1, 3, 1, 5));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 4);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0, 5, 8, 6));
}


TEST(UnixTimestampsCompressorTest, MixedSectionTest) {
  UnixTimestamps unixTimestamps = {0,2,4,   5,12,  13,14,15,16,   20,23,26,29,32,35,38,41,   50};
  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 0);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 5);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(3, 2, 4, 8, 1));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 5);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(2, 7, 1, 3, 0));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 5);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0, 5, 8, 7, 30));
}


TEST(UnixTimestampsCompressorTest, RealDataTest) {
  UnixTimestamps unixTimestamps = {1675732789987,1675732790027,1675732790067,1675732790107,1675732790147,1675732790187,1675732790227,1675732790267,1675732790307,1675732790347,1675732790467,
                                   1675732790507,1675732790547,1675732790587,1675732790627,1675732790667,1675732790707,1675732790747,1675732790867,1675732790947,1675732791027,1675732791107,
                                   1675732791187,1675732791347,1675732791387,1675732791427};

  auto compressedTimestampsContainerPb = new CompressedTimestampsContainerPb();
  TimestampsSerializer::serialize(compressedTimestampsContainerPb, unixTimestamps);

  EXPECT_EQ(compressedTimestampsContainerPb->first_unix_timestamp_ms(), 1675732789987);

  EXPECT_EQ(compressedTimestampsContainerPb->sections_sizes().size(), 4);
  EXPECT_THAT(compressedTimestampsContainerPb->sections_sizes(), ElementsAre(10, 8, 5, 3));

  EXPECT_EQ(compressedTimestampsContainerPb->inner_sections_durations_ms().size(), 4);
  EXPECT_THAT(compressedTimestampsContainerPb->inner_sections_durations_ms(), ElementsAre(40, 40, 80, 40));

  EXPECT_EQ(compressedTimestampsContainerPb->outer_sections_durations_ms().size(), 4);
  EXPECT_THAT(compressedTimestampsContainerPb->outer_sections_durations_ms(), ElementsAre(0, 480, 400, 480));
}