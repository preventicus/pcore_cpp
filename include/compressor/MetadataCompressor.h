//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_METADATACOMPRESSOR_H
#define PCORE_CPP_METADATACOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "models/Metadata.h"

namespace PCore {
  class MetadataCompressor {
   public:
    /**
     * @brief Compress to the metadataPb pointer.
     *
     * This function compresses the given metadata into metadataPb.
     *
     * @param metadataPb The pointer to be compressed in.
     * @param metadata The metadata to be compressed.
     */
    static void compress(MetadataPb* metadataPb, const Metadata& metadata);
  };
}
#endif  // PCORE_CPP_METADATACOMPRESSOR_H
