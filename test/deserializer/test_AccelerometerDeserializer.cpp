//
// Created by Steve Merschel on 30.04.25.
//

#include <gtest/gtest.h>

#include "deserializers/AccelerometerDeserializer.h"

TEST(AccelerometerDeserializerTest, Test) {
  AccelerometerPb accelerometerPb;
  accelerometerPb.set_type(AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_X_COORDINATE);
  Accelerometer accelerometer;
  AccelerometerDeserializer::deserialize(accelerometer, accelerometerPb);
  EXPECT_EQ(accelerometerPb.type(), accelerometer.type);
}