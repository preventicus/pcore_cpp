//
// Created by Steve Merschel on 28.04.25.
//

#include "decompresser/AccelerometerDecompressor.h"

using namespace PCore;

void AccelerometerDecompressor::decompress(Accelerometer& accelerometer, const AccelerometerPb& accelerometerPb) {
  accelerometer.type = accelerometerPb.type();
}