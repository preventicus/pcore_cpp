//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_METADATADECOMPRESSOR_H
#define PCORE_CPP_METADATADECOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "models/Metadata.h"

namespace PCore {
  class MetadataDecompressor {
   public:
    /**
     * @brief Decompress to the metadata reference.
     *
     * This function decompresses the given metadataPb into metadata.
     *
     * @param metadata The reference to be decompressed in.
     * @param metadataPb The metadataPb to be decompressed.
     */
    static void decompress(Metadata& metadata, const MetadataPb& metadataPb);
  };
}
#endif  // PCORE_CPP_METADATADECOMPRESSOR_H
