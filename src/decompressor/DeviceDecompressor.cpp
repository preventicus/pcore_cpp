//
// Created by Steve Merschel on 30.04.25.
//

#include "decompressor/DeviceDecompressor.h"
#include "decompressor/VersionDecompressor.h"

using namespace PCore;

void DeviceDecompressor::decompress(Device& device, const DevicePb& devicePb) {
  device.name = devicePb.name();
  device.manufacturer = devicePb.manufacturer();
  device.id = devicePb.id();

  auto version = Version();
  VersionDecompressor::decompress(version, devicePb.firmware_version());
  device.firmwareVersion = version;
}