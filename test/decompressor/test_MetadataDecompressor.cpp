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