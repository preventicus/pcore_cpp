//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_PHOTOPLETHYSMOGRAPHDECOMPRESSOR_H
#define PCORE_CPP_PHOTOPLETHYSMOGRAPHDECOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "models/Photoplethysmograph.h"

using namespace PCore;

namespace PCore {
  class PhotoplethysmographDecompressor {
   public:
    /**
     * @brief Decompress to the photoplethysmograph reference.
     *
     * This function decompresses the given photoplethysmographPb into photoplethysmograph.
     *
     * @param photoplethysmograph The reference to be decompressed in.
     * @param photoplethysmographPb The photoplethysmographPb to be decompressed.
     */
    static void decompress(Photoplethysmograph& photoplethysmograph, const PhotoplethysmographPb& photoplethysmographPb);
  };
}
#endif  // PCORE_CPP_PHOTOPLETHYSMOGRAPHDECOMPRESSOR_H
