//
// Created by Steve Merschel on 28.04.25.
//

#include "compressor/AccelerometerCompressor.h"

using namespace PCore;

void AccelerometerCompressor::compress(AccelerometerPb* accelerometerPb, const Accelerometer& accelerometer) {
  accelerometerPb->set_type(accelerometer.type);
}