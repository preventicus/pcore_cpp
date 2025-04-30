//
// Created by Steve Merschel on 05.05.25.
//

#include <gtest/gtest.h>

#include "deserializers/VersionDeserializer.h"

TEST(VersionDeserializerTest, Test) {
  VersionPb versionPb;
  versionPb.set_major(1);
  versionPb.set_minor(2);
  versionPb.set_patch(3);

  Version version;
  VersionDeserializer::deserialize(version, versionPb);

  EXPECT_EQ(version.major, 1);
  EXPECT_EQ(version.minor, 2);
  EXPECT_EQ(version.patch, 3);
}