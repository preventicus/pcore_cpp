//
// Created by Steve Merschel on 05.05.25.
//

#include <gtest/gtest.h>

#include "decompresser/VersionDecompressor.h"

TEST(VersionDecompressorTest, Test) {
  VersionPb versionPb;
  versionPb.set_major(1);
  versionPb.set_minor(2);
  versionPb.set_patch(3);

  Version version;
  VersionDecompressor::decompress(version, versionPb);

  EXPECT_EQ(version.major, 1);
  EXPECT_EQ(version.minor, 2);
  EXPECT_EQ(version.patch, 3);
}