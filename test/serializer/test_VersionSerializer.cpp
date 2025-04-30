//
// Created by Steve Merschel on 05.05.25.
//

#include <gtest/gtest.h>

#include "serializers/VersionSerializer.h"

TEST(VersionSerializerTest, Test) {
  Version version;
  version = Version{1,2,3};
  VersionPb versionPb;
  VersionSerializer::serialize(&versionPb, version);
  EXPECT_EQ(versionPb.major(), version.major);
  EXPECT_EQ(versionPb.minor(), version.minor);
  EXPECT_EQ(versionPb.patch(), version.patch);
}