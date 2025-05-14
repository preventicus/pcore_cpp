//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_ACCELEROMETERSERIALIZER_H
#define PCORE_CPP_ACCELEROMETERSERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "DataForm.h"
#include "models/Accelerometer.h"

namespace PCore {
  class AccelerometerSerializer {
   public:
    /**
     * @brief Serialize to the accelerometerPb pointer.
     *
     * This function serializes the given Accelerometers into accelerometerPb.
     *
     * @param accelerometerPb The pointer to be serialised in.
     * @param accelerometer The Accelerometers to be serialized.
     */
    static void serialize(AccelerometerPb* accelerometerPb, const Accelerometer& accelerometer);
  };
}
#endif  // PCORE_CPP_ACCELEROMETERSERIALIZER_H
