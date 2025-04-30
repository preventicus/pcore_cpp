//
// Created by Steve Merschel on 28.04.25.
//

#include "serializers/AccelerometerSerializer.h"

using namespace PCore;
// todo alle Pb als Referenz übergeben
void AccelerometerSerializer::serialize(AccelerometerPb* accelerometerPb, const Accelerometer& accelerometer) {
  accelerometerPb->set_type(accelerometer.type);
}