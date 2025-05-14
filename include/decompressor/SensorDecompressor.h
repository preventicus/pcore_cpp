
//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_SENSORDECOMPRESSOR_H
#define PCORE_CPP_SENSORDECOMPRESSOR_H

#include "DataForm.h"
#include "ProtoBufDefinitions.h"
#include "models/Sensor.h"

using namespace PCore;

namespace PCore {
  class SensorDecompressor {
   public:
    /**
     * @brief Decompress to the sensor reference.
     *
     * This function decompresses the given sensorPb into sensor.
     *
     * @param sensor The reference to be decompressed in.
     * @param sensorPb The sensorPb to be decompressed.
     */
    static void decompress(Sensor& sensor, const SensorPb& sensorPb);
  };
}

#endif  // PCORE_CPP_SENSORDECOMPRESSOR_H
