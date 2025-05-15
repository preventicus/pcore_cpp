//
// Created by Steve Merschel on 28.04.25.
//

#include "decompressor/DeviceDecompressor.h"
#include "decompressor/MetadataDecompressor.h"
#include "decompressor/VersionDecompressor.h"
#include "Exceptions.h"

using namespace PCore;

void MetadataDecompressor::decompress(Metadata& metadata, const MetadataPb& metadataPb) {

  if (840 <= metadataPb.timezone_offset_min() || metadataPb.timezone_offset_min() <= -720) {
    throw WrongValueException("MetadataDecompressor::decompress", "TimezoneOffset must be between -720 and 840");
  }

  metadata.timezoneOffsetInMin = metadataPb.timezone_offset_min();

  Version pcoreVersion;
  VersionDecompressor::decompress(pcoreVersion, metadataPb.pcore_version());
  metadata.version = pcoreVersion; // todo in metadata in pcore_version umbennenen

  Device device;
  DeviceDecompressor::decompress(device, metadataPb.device());
  metadata.device = device;
}