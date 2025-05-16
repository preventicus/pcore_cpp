//
// Created by Steve Merschel on 05.05.25.
//

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "decompressor/TimestampsDecompressor.h"
#include "util/utils.h"

using ::testing::ElementsAre;

TEST(UnixTimestampsDecompressorTest, ZeroTimestampTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 0, {0}, {0}, {0});

  UnixTimestamps unixTimestamps;

  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 0);
}

TEST(UnixTimestampsDecompressorTest, OneTimestampTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1, {0}, {0}, {1});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 1);
  EXPECT_THAT(unixTimestamps, ElementsAre(1));

}

TEST(UnixTimestampsDecompressorTest, OneSectionTest) {
  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1, {1}, {0}, {4});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 4);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4));
}

TEST(UnixTimestampsDecompressorTest, TwoSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1, {1,1}, {0,5}, {4,4});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 8);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4,6,7,8,9));
}

TEST(UnixTimestampsDecompressorTest, ThreeSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1, {1,1,1}, {0,5,5}, {4,4,3});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 11);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4,6,7,8,9,11,12,13));
}

TEST(UnixTimestampsDecompressorTest, LastSingleTimestampSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1, {1,0}, {0,5}, {4,1});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 5);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4,6));
}

TEST(UnixTimestampsDecompressorTest, FirstSingleTimestampSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1, {2,1}, {0,3}, {2,3});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 5);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,3,4,5,6));
}

TEST(UnixTimestampsDecompressorTest, ThreeSectionDifferentGapsWithSingleTimeStampTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1, {1,3,1}, {0,4,4}, {3,2,2});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 7);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,5,8,9,10));
}

TEST(UnixTimestampsDecompressorTest, ThreeSectionDifferentGapsTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1, {1,1,1}, {0,4,5}, {3,3,3});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 9);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,5,6,7,10,11,12));
}

TEST(UnixTimestampsDecompressorTest, ThreeSectionDifferentBigGapsTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1, {1,3,4}, {0,5,14}, {4,2,3});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 9);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4,6,9,20,24,28));
}

TEST(UnixTimestampsDecompressorTest, FourSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1, {1,3,1,5}, {0,5,8,6}, {4,3,3,2});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 12);
  EXPECT_THAT(unixTimestamps, ElementsAre(1,2,3,4,6,9,12,14,15,16,20,25));
}

TEST(UnixTimestampsDecompressorTest, MixedSectionTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 0, {2,7,1,3,0}, {0,5,8,7,30}, {3,2,4,8,1});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 18);
  EXPECT_THAT(unixTimestamps, ElementsAre(0,2,4,5,12,13,14,15,16,20,23,26,29,32,35,38,41,50));
}

TEST(UnixTimestampsDecompressorTest, RealDataTest) {

  CompressedTimestampsContainerPb compressedTimestampsContainerPb;
  fillCompressedTimestampsContainerPb(&compressedTimestampsContainerPb, 1675732789987, {40,40,80,40}, {0,480,400,480}, {10,8,5,3});

  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);

  EXPECT_EQ(unixTimestamps.size(), 26);
  EXPECT_THAT(unixTimestamps, ElementsAre(1675732789987,1675732790027,1675732790067,1675732790107,1675732790147,1675732790187,1675732790227,1675732790267,1675732790307,1675732790347,1675732790467,
                                          1675732790507,1675732790547,1675732790587,1675732790627,1675732790667,1675732790707,1675732790747,1675732790867,1675732790947,1675732791027,1675732791107,
                                          1675732791187,1675732791347,1675732791387,1675732791427));
}