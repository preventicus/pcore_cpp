//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_TIMESTAMPSDECOMPRESSOR_H
#define PCORE_CPP_TIMESTAMPSDECOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "models/CompressedTimestamps.h"

namespace PCore {
  class TimestampsDecompressor {
   public:
    /**
     * @brief Decompress to the unixTimestamps reference.
     *
     * This function decompresses the given unixTimestampsPb into unixTimestamps.
     *
     * @param unixTimestamps The reference to be decompressed in.
     * @param compressedTimestampsContainerPb The compressedTimestampsContainerPb to be decompressed.
     */
    static void decompress(UnixTimestamps& unixTimestamps, const CompressedTimestampsContainerPb& compressedTimestampsContainerPb);
  };
}
#endif  // PCORE_CPP_TIMESTAMPSDECOMPRESSOR_H
