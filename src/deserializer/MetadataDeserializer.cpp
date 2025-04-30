//
// Created by Steve Merschel on 28.04.25.
//

#include "deserializers/MetadataDeserializer.h"
#include "deserializers/VersionDeserializer.h"
#include "deserializers/DeviceDeserializer.h"

using namespace PCore;

void MetadataDeserializer::deserialize(Metadata& metadata, const MetadataPb& metadataPb) {

  metadata.timezoneOffsetInMin = metadataPb.timezone_offset_min();

  auto pcoreVersion = Version(); // todo ggf. überall Version pcoreVersion;
  VersionDeserializer::deserialize(pcoreVersion, metadataPb.pcore_version());
  metadata.version = pcoreVersion; // todo in metadata in pcore_version umbennenen

  auto device = Device();
  DeviceDeserializer::deserialize(device, metadataPb.device());
  metadata.device = device;
}