//
// Created by Steve Merschel on 28.04.25.
//

#include "Exceptions.h"
#include "serializers/MetadataSerializer.h"
#include "serializers/VersionSerializer.h"
#include "serializers/DeviceSerializer.h"
#include "pcoreConfig.h"

using namespace PCore;

void MetadataSerializer::serialize(MetadataPb* metadataPb, const Metadata& metadata) {
  if (840 <= metadata.timezoneOffsetInMin || metadata.timezoneOffsetInMin <= -720) {
    throw WrongValueException("Serializer::serialize", "TimezoneOffset must be between -720 and 840");
  }
  metadataPb->set_timezone_offset_min(metadata.timezoneOffsetInMin);

  auto* versionPb = metadataPb->mutable_pcore_version();
  Version version{PCORE_VERSION_MAJOR, PCORE_VERSION_MINOR, PCORE_VERSION_PATCH};
  VersionSerializer::serialize(versionPb, version);

  auto* devicePb = metadataPb->mutable_device();
  DeviceSerializer::serialize(devicePb, metadata.device);
}