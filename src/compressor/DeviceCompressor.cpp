//
// Created by Steve Merschel on 30.04.25.
//

#include "serializers/DeviceSerializer.h"
#include "serializers/VersionSerializer.h"

using namespace PCore;

void DeviceSerializer::serialize(DevicePb* devicePb, const Device& device) {
  devicePb->set_name(device.name);
  devicePb->set_manufacturer(device.manufacturer);
  devicePb->set_id(device.id);
  auto* versionPb = devicePb->mutable_firmware_version();
  VersionSerializer::serialize(versionPb, device.firmwareVersion);
}