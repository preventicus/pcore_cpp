//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_PHOTOPLETHYSMOGRAPHDESERIALIZER_H
#define PCORE_CPP_PHOTOPLETHYSMOGRAPHDESERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "models/Photoplethysmograph.h"

using namespace PCore;

namespace PCore {
  class PhotoplethysmographDeserializer {
   public:
    /**
     * @brief Deserialize to the photoplethysmograph reference.
     *
     * This function deserializes the given photoplethysmographPb into photoplethysmograph.
     *
     * @param photoplethysmograph The reference to be deserialized in.
     * @param photoplethysmographPb The photoplethysmographPb to be deserialized.
     */
    static void deserialize(Photoplethysmograph& photoplethysmograph, const PhotoplethysmographPb& photoplethysmographPb);
  };
}
#endif  // PCORE_CPP_PHOTOPLETHYSMOGRAPHDESERIALIZER_H
