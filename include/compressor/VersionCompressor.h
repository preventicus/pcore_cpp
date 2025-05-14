//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_VERSIONCOMPRESSOR_H
#define PCORE_CPP_VERSIONCOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "models/Version.h"

namespace PCore {
  class VersionCompressor {
   public:
    /**
     * @brief Compress to the versionPb pointer.
     *
     * This function compresses the given version into versionPb.
     * The Version is set automatically.
     *
     * @param versionPb The pointer to be compressed in.
     * @param version The version to be compressed.
     */
    static void compress(VersionPb* versionPb, const Version& version);
  };
}
#endif  // PCORE_CPP_VERSIONCOMPRESSOR_H
