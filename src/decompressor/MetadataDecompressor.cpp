//
// Created by Steve Merschel on 28.04.25.
//

#include "decompresser/DeviceDecompressor.h"
#include "decompresser/MetadataDecompressor.h"
#include "decompresser/VersionDecompressor.h"

using namespace PCore;

void MetadataDecompressor::decompress(Metadata& metadata, const MetadataPb& metadataPb) {

  metadata.timezoneOffsetInMin = metadataPb.timezone_offset_min();

  auto pcoreVersion = Version(); // todo ggf. überall Version pcoreVersion;
  VersionDecompressor::decompress(pcoreVersion, metadataPb.pcore_version());
  metadata.version = pcoreVersion; // todo in metadata in pcore_version umbennenen

  auto device = Device();
  DeviceDecompressor::decompress(device, metadataPb.device());
  metadata.device = device;
}