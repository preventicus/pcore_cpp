//
// Created by Steve Merschel on 28.04.25.
//

#include "deserializers/AccelerometerDeserializer.h"

using namespace PCore;

void AccelerometerDeserializer::deserialize(Accelerometer& accelerometer, const AccelerometerPb& accelerometerPb) {
  accelerometer.type = accelerometerPb.type();
}