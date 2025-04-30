//
// Created by Steve Merschel on 05.05.25.
//

#include <gtest/gtest.h>

#include "models/Photoplethysmograph.h"
#include "serializers/DeviceSerializer.h"

TEST(DeviceSerializertest, Test) {
  Device device;
  device.name = "ABC";
  device.manufacturer = "XYZ";
  device.id = "123CBA";
  device.firmwareVersion = {1,2,3};
  DevicePb devicePb;
  DeviceSerializer::serialize(&devicePb, device);

  EXPECT_TRUE(devicePb.has_firmware_version());
  EXPECT_EQ(devicePb.firmware_version().major(), device.firmwareVersion.major);
  EXPECT_EQ(devicePb.firmware_version().minor(), device.firmwareVersion.minor);
  EXPECT_EQ(devicePb.firmware_version().patch(), device.firmwareVersion.patch);

  EXPECT_EQ(devicePb.name(), device.name);
  EXPECT_EQ(devicePb.manufacturer(), device.manufacturer);
  EXPECT_EQ(devicePb.id(), device.id);
}

