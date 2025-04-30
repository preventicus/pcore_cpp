//
// Created by Steve Merschel on 30.04.25.
//

#include "deserializers/DeviceDeserializer.h"
#include "deserializers/VersionDeserializer.h"

using namespace PCore;

void DeviceDeserializer::deserialize(Device& device, const DevicePb& devicePb) {
  device.name = devicePb.name();
  device.manufacturer = devicePb.manufacturer();
  device.id = devicePb.id();

  auto version = Version();
  VersionDeserializer::deserialize(version, devicePb.firmware_version());
  device.firmwareVersion = version;
}