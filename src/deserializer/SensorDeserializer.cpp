//
// Created by Steve Merschel on 30.04.25.
//

//todo überall Lizenz hinzufügen

#include "Exceptions.h"
#include "models/Values.h"
#include "deserializers/AccelerometerDeserializer.h"
#include "deserializers/PhotoplethysmographDeserializer.h"
#include "deserializers/SensorDeserializer.h"

using namespace PCore;

void SensorDeserializer::deserialize(Sensor& sensor, const SensorPb& sensorPb) {

  if (sensorPb.has_photoplethysmograph()) {
    Photoplethysmograph photoplethysmograph;
    PhotoplethysmographDeserializer::deserialize(photoplethysmograph, sensorPb.photoplethysmograph());
    sensor.type = photoplethysmograph;
  }

  if (sensorPb.has_accelerometer()) {
    Accelerometer accelerometer;
    AccelerometerDeserializer::deserialize(accelerometer, sensorPb.accelerometer());
    sensor.type = accelerometer;
  }

  if (sensorPb.has_int_values_container()) {
    const auto valuesPb = sensorPb.int_values_container().values();
    const auto sizeValuesPb = valuesPb.size();
    IntValues values;
    values.resize(sizeValuesPb);
    values[0] = valuesPb[0];
    for (int i = 1; i < sizeValuesPb; i++) {  // int i, since protobuf works internally with int
      values[i] = valuesPb[i] + values[i-1];
    }
    sensor.values = values;
  }

  if (sensorPb.has_double_values_container()) {
    const auto valuesPb = sensorPb.double_values_container().values();
    const auto sizeValuesPb = valuesPb.size();
    DoubleValues values;
    values.resize(sizeValuesPb);
    for (int i = 0; i < sizeValuesPb; i++) {  // int i, since protobuf works internally with int
      values[i] = valuesPb[i];
    }
    sensor.values = values;
  }
}