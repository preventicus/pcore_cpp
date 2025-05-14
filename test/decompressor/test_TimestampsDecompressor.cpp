//
// Created by Steve Merschel on 05.05.25.
//

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "decompressor/TimestampsDecompressor.h"

using ::testing::ElementsAre;

TEST(UnixTimestampsDecompressorTest, ZeroTimestampTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_sections_sizes(0);

  UnixTimestamps unixTimestamps;

  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 0);
}

TEST(UnixTimestampsDecompressorTest, OneTimestampTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1);

  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_sections_sizes(1);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 1);
  EXPECT_THAT(unixTimestamps, ElementsAre(1));

}

TEST(UnixTimestampsDecompressorTest, OneSectionTest) {
  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_sections_sizes(4);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 4);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4));
}

TEST(UnixTimestampsDecompressorTest, TwoSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(5);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_sections_sizes(4);
  compressedTimestampsContainerPb.add_sections_sizes(4);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 8);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4,6,7,8,9));
}

TEST(UnixTimestampsDecompressorTest, ThreeSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(5);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(5);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_sections_sizes(4);
  compressedTimestampsContainerPb.add_sections_sizes(4);
  compressedTimestampsContainerPb.add_sections_sizes(3);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 11);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4,6,7,8,9,11,12,13));
}

TEST(UnixTimestampsDecompressorTest, LastSingleTimestampSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(5);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_sections_sizes(4);
  compressedTimestampsContainerPb.add_sections_sizes(1);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 5);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4,6));
}

TEST(UnixTimestampsDecompressorTest, FirstSingleTimestampSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(3);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(2);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_sections_sizes(2);
  compressedTimestampsContainerPb.add_sections_sizes(3);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 5);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,3,4,5,6));
}

TEST(UnixTimestampsDecompressorTest, ThreeSectionDifferentGapsWithSingleTimeStampTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(4);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(4);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(3);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_sections_sizes(3);
  compressedTimestampsContainerPb.add_sections_sizes(2);
  compressedTimestampsContainerPb.add_sections_sizes(2);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 7);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,5,8,9,10));
}

TEST(UnixTimestampsDecompressorTest, ThreeSectionDifferentGapsTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(4);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(5);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_sections_sizes(3);
  compressedTimestampsContainerPb.add_sections_sizes(3);
  compressedTimestampsContainerPb.add_sections_sizes(3);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 9);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,5,6,7,10,11,12));
}

TEST(UnixTimestampsDecompressorTest, ThreeSectionDifferentBigGapsTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(5);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(14);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(3);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(4);
  compressedTimestampsContainerPb.add_sections_sizes(4);
  compressedTimestampsContainerPb.add_sections_sizes(2);
  compressedTimestampsContainerPb.add_sections_sizes(3);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 9);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4,6,9,20,24,28));
}

TEST(UnixTimestampsDecompressorTest, FourSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(5);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(8);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(6);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(3);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(5);
  compressedTimestampsContainerPb.add_sections_sizes(4);
  compressedTimestampsContainerPb.add_sections_sizes(3);
  compressedTimestampsContainerPb.add_sections_sizes(3);
  compressedTimestampsContainerPb.add_sections_sizes(2);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 12);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4,6,9,12,14,15,16,20,25));
}

TEST(UnixTimestampsDecompressorTest, MixedSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(5);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(8);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(7);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(30);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(2);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(7);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(1);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(3);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_sections_sizes(3);
  compressedTimestampsContainerPb.add_sections_sizes(2);
  compressedTimestampsContainerPb.add_sections_sizes(4);
  compressedTimestampsContainerPb.add_sections_sizes(8);
  compressedTimestampsContainerPb.add_sections_sizes(1);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 18);
  EXPECT_THAT(unixTimestamps, ElementsAre(0,2,4,5,12,13,14,15,16,20,23,26,29,32,35,38,41,50));
}

TEST(UnixTimestampsDecompressorTest, RealDataTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  compressedTimestampsContainerPb.set_first_unix_timestamp_ms(1675732789987);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(480);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(400);
  compressedTimestampsContainerPb.add_outer_sections_durations_ms(480);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(40);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(40);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(80);
  compressedTimestampsContainerPb.add_inner_sections_durations_ms(40);
  compressedTimestampsContainerPb.add_sections_sizes(10);
  compressedTimestampsContainerPb.add_sections_sizes(8);
  compressedTimestampsContainerPb.add_sections_sizes(5);
  compressedTimestampsContainerPb.add_sections_sizes(3);

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 26);
  EXPECT_THAT(unixTimestamps, ElementsAre(1675732789987,1675732790027,1675732790067,1675732790107,1675732790147,1675732790187,1675732790227,1675732790267,1675732790307,1675732790347,1675732790467,
                                          1675732790507,1675732790547,1675732790587,1675732790627,1675732790667,1675732790707,1675732790747,1675732790867,1675732790947,1675732791027,1675732791107,
                                          1675732791187,1675732791347,1675732791387,1675732791427));
}