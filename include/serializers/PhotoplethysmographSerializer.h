//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_PHOTOPLETHYSMOGRAPHSERIALIZER_H
#define PCORE_CPP_PHOTOPLETHYSMOGRAPHSERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "models/Photoplethysmograph.h"

using namespace PCore;

namespace PCore {
  class PhotoplethysmographSerializer {
   public:
    /**
     * @brief Serialize to the photoplethysmographPb pointer.
     *
     * This function serializes the given photoplethysmograph into photoplethysmographPb.
     *
     * @param photoplethysmographPb The pointer to be serialised in.
     * @param photoplethysmograph The photoplethysmograph to be serialized.
     */
    static void serialize(PhotoplethysmographPb* photoplethysmographPb, const Photoplethysmograph& photoplethysmograph);
  };
}
#endif  // PCORE_CPP_PHOTOPLETHYSMOGRAPHSERIALIZER_H
