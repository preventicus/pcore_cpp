//
// Created by Steve Merschel on 05.05.25.
//

#include <gtest/gtest.h>

#include "pcoreConfig.h"
#include "serializers/MetadataSerializer.h"
#include "Exceptions.h"

TEST(MetadataCompressorTest, Test) {
  Metadata metadata;
  metadata.device = Device{"ABC", "XYZ", "123", {3,4,1}};
  metadata.timezoneOffsetInMin = 400;

  MetadataPb metadataPb;
  MetadataSerializer::serialize(&metadataPb, metadata);
  EXPECT_TRUE(metadataPb.has_pcore_version());
  EXPECT_EQ(metadataPb.pcore_version().major(), PCORE_VERSION_MAJOR);
  EXPECT_EQ(metadataPb.pcore_version().minor(), PCORE_VERSION_MINOR);
  EXPECT_EQ(metadataPb.pcore_version().patch(), PCORE_VERSION_PATCH);

  EXPECT_TRUE(metadataPb.has_device());
  EXPECT_EQ(metadataPb.device().name(), metadata.device.name);
  EXPECT_EQ(metadataPb.device().manufacturer(), metadata.device.manufacturer);
  EXPECT_EQ(metadataPb.device().id(), metadata.device.id);

  EXPECT_TRUE(metadataPb.device().has_firmware_version());
  EXPECT_EQ(metadataPb.device().firmware_version().major(), metadata.device.firmwareVersion.major);
  EXPECT_EQ(metadataPb.device().firmware_version().minor(), metadata.device.firmwareVersion.minor);
  EXPECT_EQ(metadataPb.device().firmware_version().patch(), metadata.device.firmwareVersion.patch);
}

TEST(MetadataCompressorTest, WrontTimeZoneOffsetPositiveTest) {
  Metadata metadata;
  MetadataPb metadataPb;
  metadata.timezoneOffsetInMin = -1000;
  EXPECT_THROW(MetadataSerializer::serialize(&metadataPb, metadata), WrongValueException);
}

TEST(MetadataCompressorTest, WrontTimeZoneOffsetNegativeTest) {
  Metadata metadata;
  MetadataPb metadataPb;
  metadata.timezoneOffsetInMin = 1000;
  EXPECT_THROW(MetadataSerializer::serialize(&metadataPb, metadata), WrongValueException);
}
