//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_ACCELEROMETERCOMPRESSOR_H
#define PCORE_CPP_ACCELEROMETERCOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "DataForm.h"
#include "models/Accelerometer.h"

namespace PCore {
  class AccelerometerCompressor {
   public:
    /**
     * @brief Compress to the accelerometerPb pointer.
     *
     * This function compresses the given Accelerometers into accelerometerPb.
     *
     * @param accelerometerPb The pointer to be compressed in.
     * @param accelerometer The Accelerometers to be compressed.
     */
    static void compress(AccelerometerPb* accelerometerPb, const Accelerometer& accelerometer);
  };
}
#endif  // PCORE_CPP_ACCELEROMETERCOMPRESSOR_H
