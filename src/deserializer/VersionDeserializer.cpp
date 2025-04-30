//
// Created by Steve Merschel on 28.04.25.
//

#include "deserializers/VersionDeserializer.h"
using namespace PCore;

void VersionDeserializer::deserialize(Version& version, const VersionPb& versionPb) {
  version.major = versionPb.major();
  version.minor = versionPb.minor();
  version.patch = versionPb.patch();
}
