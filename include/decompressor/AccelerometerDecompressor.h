//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_ACCELEROMETERDECOMPRESSOR_H
#define PCORE_CPP_ACCELEROMETERDECOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "DataForm.h" // todo DataForm entfernen
#include "models/Accelerometer.h"

namespace PCore {
  class AccelerometerDecompressor {
   public:
    /**
     * @brief Decompress to the accelerometer reference.
     *
     * This function decompresses the given accelerometerPb into accelerometer.
     *
     * @param accelerometer The reference to be decompressed in.
     * @param accelerometerPb The accelerometerPb to be decompressed.
     */
    static void decompress(Accelerometer& accelerometer, const AccelerometerPb& accelerometerPb);
  };
}
#endif  // PCORE_CPP_ACCELEROMETERDECOMPRESSOR_H
