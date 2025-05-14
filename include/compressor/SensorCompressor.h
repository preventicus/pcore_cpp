
//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_SENSORCOMPRESSOR_H
#define PCORE_CPP_SENSORCOMPRESSOR_H

#include "DataForm.h"
#include "ProtoBufDefinitions.h"
#include "models/Sensor.h"

using namespace PCore;

namespace PCore {
  class SensorCompressor {
   public:
    /**
     * @brief Compress to the sensorPb pointer.
     *
     * This function compresses the given sensor into sensorPb.
     *
     * @param sensorPb The pointer to be compressed in.
     * @param sensor The sensor to be compressed.
     */
    static void compress(SensorPb* sensorPb, const Sensor& sensor);
  };
}

#endif  // PCORE_CPP_SENSORCOMPRESSOR_H
