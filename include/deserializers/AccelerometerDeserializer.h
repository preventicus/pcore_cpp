//
// Created by Steve Merschel on 28.04.25.
//

#ifndef PCORE_CPP_ACCELEROMETERDESERIALIZER_H
#define PCORE_CPP_ACCELEROMETERDESERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "DataForm.h" // todo DataForm entfernen
#include "models/Accelerometer.h"

namespace PCore {
  class AccelerometerDeserializer {
   public:
    /**
     * @brief Deserialize to the accelerometer reference.
     *
     * This function deserializes the given accelerometerPb into accelerometer.
     *
     * @param accelerometer The reference to be deserialized in.
     * @param accelerometerPb The accelerometerPb to be deserialized.
     */
    static void deserialize(Accelerometer& accelerometer, const AccelerometerPb& accelerometerPb);
  };
}
#endif  // PCORE_CPP_ACCELEROMETERDESERIALIZER_H
