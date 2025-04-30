//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_VERSIONDESERIALIZER_H
#define PCORE_CPP_VERSIONDESERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "models/Version.h"

namespace PCore {
  class VersionDeserializer {
   public:
    /**
     * @brief Deserialize to the version reference.
     *
     * This function deserializes the given versionPb into version.
     *
     * @param version The reference to be deserialized in.
     * @param versionPb The versionPb to be deserialized.
     */
    static void deserialize(Version& version, const VersionPb& versionPb);
  };
}
#endif  // PCORE_CPP_VERSIONDESERIALIZER_H
