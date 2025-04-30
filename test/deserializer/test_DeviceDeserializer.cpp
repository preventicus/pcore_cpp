//
// Created by Steve Merschel on 05.05.25.
//

#include <gtest/gtest.h>

#include "models/Photoplethysmograph.h"
#include "deserializers/DeviceDeserializer.h"

TEST(DeviceDeserializertest, Test) {

  DevicePb devicePb;
  devicePb.set_name("ABC");
  devicePb.set_id("123CBA");
  devicePb.set_manufacturer("XYZ");

  auto* versionPb = devicePb.mutable_firmware_version();
  versionPb->set_major(1);
  versionPb->set_minor(1);
  versionPb->set_patch(1);

  Device device;
  DeviceDeserializer::deserialize(device, devicePb);

  EXPECT_EQ(devicePb.name(), device.name);
  EXPECT_EQ(devicePb.manufacturer(), device.manufacturer);
  EXPECT_EQ(devicePb.id(), device.id);
  EXPECT_EQ(devicePb.firmware_version().major(), device.firmwareVersion.major);
  EXPECT_EQ(devicePb.firmware_version().minor(), device.firmwareVersion.minor);
  EXPECT_EQ(devicePb.firmware_version().patch(), device.firmwareVersion.patch);

}

