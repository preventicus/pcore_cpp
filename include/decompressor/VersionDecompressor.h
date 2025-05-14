//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_VERSIONDECOMPRESSOR_H
#define PCORE_CPP_VERSIONDECOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "models/Version.h"

namespace PCore {
  class VersionDecompressor {
   public:
    /**
     * @brief Decompress to the version reference.
     *
     * This function decompresses the given versionPb into version.
     *
     * @param version The reference to be decompressed in.
     * @param versionPb The versionPb to be decompressed.
     */
    static void decompress(Version& version, const VersionPb& versionPb);
  };
}
#endif  // PCORE_CPP_VERSIONDECOMPRESSOR_H
