//
// Created by Steve Merschel on 05.05.25.
//

#include <gtest/gtest.h>

#include "decompressor/MetadataDecompressor.h"
#include "pcoreConfig.h"
#include "Exceptions.h"

TEST(MetadataDecompressorTest, Test) {

  MetadataPb metadataPb;

  auto* pcoreVersionPb = metadataPb.mutable_pcore_version();
  pcoreVersionPb->set_major(PCORE_VERSION_MAJOR);
  pcoreVersionPb->set_minor(PCORE_VERSION_MINOR);
  pcoreVersionPb->set_patch(PCORE_VERSION_PATCH);

  auto* devicePb = metadataPb.mutable_device();
  auto* firmwareVersionPb = devicePb->mutable_firmware_version();
  firmwareVersionPb->set_major(3);
  firmwareVersionPb->set_minor(4);
  firmwareVersionPb->set_patch(1);

  devicePb->set_name("ABC");
  devicePb->set_manufacturer("XYZ");
  devicePb->set_id("123");

  Metadata metadata;
  MetadataDecompressor::decompress(metadata, metadataPb);

  EXPECT_EQ(metadataPb.pcore_version().major(), PCORE_VERSION_MAJOR);
  EXPECT_EQ(metadataPb.pcore_version().minor(), PCORE_VERSION_MINOR);
  EXPECT_EQ(metadataPb.pcore_version().patch(), PCORE_VERSION_PATCH);

  EXPECT_EQ(metadataPb.device().name(), metadata.device.name);
  EXPECT_EQ(metadataPb.device().manufacturer(), metadata.device.manufacturer);
  EXPECT_EQ(metadataPb.device().id(), metadata.device.id);

  EXPECT_EQ(metadataPb.device().firmware_version().major(), metadata.device.firmwareVersion.major);
  EXPECT_EQ(metadataPb.device().firmware_version().minor(), metadata.device.firmwareVersion.minor);
  EXPECT_EQ(metadataPb.device().firmware_version().patch(), metadata.device.firmwareVersion.patch);
}

TEST(MetadataDecompressorTest, WrongTimeZoneOffsetPositiveTest) {
  Metadata metadata;
  MetadataPb metadataPb;
  metadataPb.set_timezone_offset_min(841);
  EXPECT_THROW(MetadataDecompressor::decompress(metadata, metadataPb), WrongValueException);
}

TEST(MetadataDecompressorTest, WrongTimeZoneOffsetNegativeTest) {
  Metadata metadata;
  MetadataPb metadataPb;
  metadataPb.set_timezone_offset_min(-721);
  EXPECT_THROW(MetadataDecompressor::decompress(metadata, metadataPb), WrongValueException);
}