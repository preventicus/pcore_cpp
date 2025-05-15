//
// Created by Steve Merschel on 28.04.25.
//

#include "decompressor/DeviceDecompressor.h"
#include "decompressor/MetadataDecompressor.h"
#include "decompressor/VersionDecompressor.h"

using namespace PCore;

void MetadataDecompressor::decompress(Metadata& metadata, const MetadataPb& metadataPb) {

  metadata.timezoneOffsetInMin = metadataPb.timezone_offset_min();

  Version pcoreVersion;
  VersionDecompressor::decompress(pcoreVersion, metadataPb.pcore_version());
  metadata.version = pcoreVersion; // todo in metadata in pcore_version umbennenen

  Device device;
  DeviceDecompressor::decompress(device, metadataPb.device());
  metadata.device = device;
}