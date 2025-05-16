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

#include "models/Photoplethysmograph.h"
#include "compressor/DeviceCompressor.h"

TEST(DeviceCompressorTest, Test) {
  Device device;
  device.name = "ABC";
  device.manufacturer = "XYZ";
  device.id = "123CBA";
  device.firmwareVersion = {1,2,3};
  DevicePb devicePb;
  DeviceCompressor::compress(&devicePb, device);

  EXPECT_TRUE(devicePb.has_firmware_version());
  EXPECT_EQ(devicePb.firmware_version().major(), device.firmwareVersion.major);
  EXPECT_EQ(devicePb.firmware_version().minor(), device.firmwareVersion.minor);
  EXPECT_EQ(devicePb.firmware_version().patch(), device.firmwareVersion.patch);

  EXPECT_EQ(devicePb.name(), device.name);
  EXPECT_EQ(devicePb.manufacturer(), device.manufacturer);
  EXPECT_EQ(devicePb.id(), device.id);
}

