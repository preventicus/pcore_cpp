//
// Created by Steve Merschel on 28.04.25.
//

#include "decompressor/VersionDecompressor.h"
using namespace PCore;

void VersionDecompressor::decompress(Version& version, const VersionPb& versionPb) {
  version.major = versionPb.major();
  version.minor = versionPb.minor();
  version.patch = versionPb.patch();
}
