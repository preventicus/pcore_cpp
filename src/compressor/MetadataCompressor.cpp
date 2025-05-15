//
// Created by Steve Merschel on 28.04.25.
//

#include "compressor/MetadataCompressor.h"
#include "Exceptions.h"
#include "pcoreConfig.h"
#include "compressor/DeviceCompressor.h"
#include "compressor/VersionCompressor.h"

using namespace PCore;

void MetadataCompressor::compress(MetadataPb* metadataPb, const Metadata& metadata) {
  if (840 <= metadata.timezoneOffsetInMin || metadata.timezoneOffsetInMin <= -720) {
    throw WrongValueException("MetadataCompressor::compress", "TimezoneOffset must be between -720 and 840");
  }
  metadataPb->set_timezone_offset_min(metadata.timezoneOffsetInMin);

  auto* versionPb = metadataPb->mutable_pcore_version();
  Version version{PCORE_VERSION_MAJOR, PCORE_VERSION_MINOR, PCORE_VERSION_PATCH};
  VersionCompressor::compress(versionPb, version);

  auto* devicePb = metadataPb->mutable_device();
  DeviceCompressor::compress(devicePb, metadata.device);
}