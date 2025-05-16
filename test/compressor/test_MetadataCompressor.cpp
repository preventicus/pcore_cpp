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

#include "pcoreConfig.h"
#include "compressor/MetadataCompressor.h"
#include "Exceptions.h"

TEST(MetadataCompressorTest, Test) {
  Metadata metadata;
  metadata.device = Device{"ABC", "XYZ", "123", {3,4,1}};
  metadata.timezoneOffsetInMin = 400;

  MetadataPb metadataPb;
  MetadataCompressor::compress(&metadataPb, metadata);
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

TEST(MetadataCompressorTest, WrongTimeZoneOffsetPositiveTest) {
  Metadata metadata;
  MetadataPb metadataPb;
  metadata.timezoneOffsetInMin = 841;
  EXPECT_THROW(MetadataCompressor::compress(&metadataPb, metadata), WrongValueException);
}

TEST(MetadataCompressorTest, WrongTimeZoneOffsetNegativeTest) {
  Metadata metadata;
  MetadataPb metadataPb;
  metadata.timezoneOffsetInMin = -721;
  EXPECT_THROW(MetadataCompressor::compress(&metadataPb, metadata), WrongValueException);
}
