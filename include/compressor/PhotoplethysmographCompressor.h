//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_PHOTOPLETHYSMOGRAPHCOMPRESSOR_H
#define PCORE_CPP_PHOTOPLETHYSMOGRAPHCOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "models/Photoplethysmograph.h"

using namespace PCore;

namespace PCore {
  class PhotoplethysmographCompressor {
   public:
    /**
     * @brief Compress to the photoplethysmographPb pointer.
     *
     * This function compresses the given photoplethysmograph into photoplethysmographPb.
     *
     * @param photoplethysmographPb The pointer to be compressed in.
     * @param photoplethysmograph The photoplethysmograph to be compressed.
     */
    static void compress(PhotoplethysmographPb* photoplethysmographPb, const Photoplethysmograph& photoplethysmograph);
  };
}
#endif  // PCORE_CPP_PHOTOPLETHYSMOGRAPHCOMPRESSOR_H
