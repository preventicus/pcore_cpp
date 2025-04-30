//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_HEADERSERIALIZER_H
#define PCORE_CPP_HEADERSERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "models/Metadata.h"

namespace PCore {
  class MetadataSerializer {
   public:
    /**
     * @brief Serialize to the metadataPb pointer.
     *
     * This function serializes the given metadata into metadataPb.
     *
     * @param metadataPb The pointer to be serialised in.
     * @param metadata The metadata to be serialized.
     */
    static void serialize(MetadataPb* metadataPb, const Metadata& metadata);
  };
}
#endif  // PCORE_CPP_HEADERSERIALIZER_H
