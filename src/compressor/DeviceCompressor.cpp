//
// Created by Steve Merschel on 30.04.25.
//

#include "compressor/DeviceCompressor.h"
#include "compressor/VersionCompressor.h"

using namespace PCore;

void DeviceCompressor::compress(DevicePb* devicePb, const Device& device) {
  devicePb->set_name(device.name);
  devicePb->set_manufacturer(device.manufacturer);
  devicePb->set_id(device.id);
  auto* versionPb = devicePb->mutable_firmware_version();
  VersionCompressor::compress(versionPb, device.firmwareVersion);
}