
//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_SENSORDESERIALIZER_H
#define PCORE_CPP_SENSORDESERIALIZER_H

#include "DataForm.h"
#include "ProtoBufDefinitions.h"
#include "models/Sensor.h"

using namespace PCore;

namespace PCore {
  class SensorDeserializer {
   public:
    /**
     * @brief Deserialize to the sensor reference.
     *
     * This function deserializes the given sensorPb into sensor.
     *
     * @param sensor The reference to be deserialized in.
     * @param sensorPb The sensorPb to be deserialized.
     */
    static void deserialize(Sensor& sensor, const SensorPb& sensorPb);
  };
}

#endif  // PCORE_CPP_SENSORDESERIALIZER_H
