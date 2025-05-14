//
// Created by Steve Merschel on 30.04.25.
//

#include <gtest/gtest.h>

#include "compressor/AccelerometerCompressor.h"

TEST(AccelerometerCompressorTest, Test) {
  Accelerometer accelerometer;
  accelerometer.type = AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_X_COORDINATE;
  AccelerometerPb accelerometerPb;
  AccelerometerCompressor::compress(&accelerometerPb, accelerometer);
  EXPECT_EQ(accelerometerPb.type(), accelerometer.type);
}