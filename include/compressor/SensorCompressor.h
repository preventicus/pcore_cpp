
//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_SENSORSERIALIZER_H
#define PCORE_CPP_SENSORSERIALIZER_H

#include "DataForm.h"
#include "ProtoBufDefinitions.h"
#include "models/Sensor.h"

using namespace PCore;

namespace PCore {
  class SensorSerializer {
   public:
    /**
     * @brief Serialize to the sensorPb pointer.
     *
     * This function serializes the given sensor into sensorPb.
     *
     * @param sensorPb The pointer to be serialised in.
     * @param sensor The sensor to be serialized.
     */
    static void serialize(SensorPb* sensorPb, const Sensor& sensor);
  };
}

#endif  // PCORE_CPP_SENSORSERIALIZER_H
