//
// Created by Steve Merschel on 28.04.25.
//

#include "compressor/VersionCompressor.h"
using namespace PCore;

void VersionCompressor::compress(VersionPb* versionPb, const Version& version) {
  versionPb->set_major(version.major);
  versionPb->set_minor(version.minor);
  versionPb->set_patch(version.patch);
}

//todo über all noexcept hinzufügen wo es nötig ist