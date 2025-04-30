//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_HEADERDESERIALIZER_H
#define PCORE_CPP_HEADERDESERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "models/Metadata.h"

namespace PCore {
  class MetadataDeserializer {
   public:
    /**
     * @brief Deserialize to the metadata reference.
     *
     * This function deserializes the given metadataPb into metadata.
     *
     * @param metadata The reference to be deserialized in.
     * @param metadataPb The metadataPb to be deserialized.
     */
    static void deserialize(Metadata& metadata, const MetadataPb& metadataPb);
  };
}
#endif  // PCORE_CPP_HEADERDESERIALIZER_H
