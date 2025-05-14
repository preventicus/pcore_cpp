//
// Created by Steve Merschel on 30.04.25.
//

#include <gtest/gtest.h>

#include "serializers/AccelerometerSerializer.h"

TEST(AccelerometerCompressorTest, Test) {
  Accelerometer accelerometer;
  accelerometer.type = AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_X_COORDINATE;
  AccelerometerPb accelerometerPb;
  AccelerometerSerializer::serialize(&accelerometerPb, accelerometer);
  EXPECT_EQ(accelerometerPb.type(), accelerometer.type);
}