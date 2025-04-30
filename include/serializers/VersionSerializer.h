//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_VERSIONSERIALIZER_H
#define PCORE_CPP_VERSIONSERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "models/Version.h"

namespace PCore {
  class VersionSerializer {
   public:
    /**
     * @brief Serialize to the versionPb pointer.
     *
     * This function serializes the given version into versionPb.
     * The Version is set automatically.
     *
     * @param versionPb The pointer to be serialised in. // todo serialised über all zu serialized
     * @param version The version to be serialized.
     */
    static void serialize(VersionPb* versionPb, const Version& version);
  };
}
#endif  // PCORE_CPP_VERSIONSERIALIZER_H
