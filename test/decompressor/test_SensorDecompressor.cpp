//
// Created by Steve Merschel on 06.05.25.
//

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "decompresser/SensorDecompressor.h"

using ::testing::ElementsAre;

TEST(SensorDecompressorTest, ACCTest) {
  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(3);
  sensorPb.mutable_int_values_container()->add_values(1);

  sensorPb.mutable_accelerometer()->set_type(AccelerometerPb::TYPE_X_COORDINATE);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_TRUE(sensor.typeHolds<Accelerometer>());
  EXPECT_FALSE(sensor.typeHolds<Photoplethysmograph>());

  EXPECT_TRUE(sensor.valuesHolds<IntValues>());
  EXPECT_FALSE(sensor.valuesHolds<DoubleValues>());

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 2);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(3, 4));
}

TEST(SensorDecompressorTest, PPGTest) {

  SensorPb sensorPb;
  sensorPb.mutable_double_values_container()->add_values(3.1234);
  sensorPb.mutable_double_values_container()->add_values(4.1234);

  sensorPb.mutable_photoplethysmograph()->set_wavelength_nm(300);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_TRUE(sensor.typeHolds<Photoplethysmograph>());
  EXPECT_FALSE(sensor.typeHolds<Accelerometer>());

  EXPECT_FALSE(sensor.valuesHolds<IntValues>());
  EXPECT_TRUE(sensor.valuesHolds<DoubleValues>());

  EXPECT_EQ(std::get<DoubleValues>(*sensor.values).size(), 2);
  EXPECT_THAT(std::get<DoubleValues>(*sensor.values), ElementsAre(3.1234, 4.1234));
}

TEST(SensorDecompressorTest, MaxValueTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(INT32_MAX);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(-INT32_MAX);
  sensorPb.mutable_int_values_container()->add_values(INT32_MAX);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(INT32_MAX, INT32_MAX, 0, INT32_MAX));
}

TEST(SensorDecompressorTest, EmptyIntValuesTest) {

  SensorPb sensorPb;

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_FALSE(sensor.valuesHolds<IntValues>());
  EXPECT_FALSE(sensor.valuesHolds<DoubleValues>());
}

TEST(SensorDecompressorTest, OneIntValuesTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(1);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 1);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(1));
}

TEST(SensorDecompressorTest, SingleZeroIntValueTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(0);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 1);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(0));
}

TEST(SensorDecompressorTest, SingleNegativeIntValueTest) {
  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(-42);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 1);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(-42));
}

TEST(SensorDecompressorTest, ConstPositiveIntValuesTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(0);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 4);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(1,1,1,1));
}

TEST(SensorDecompressorTest, ConstZeroIntValuesTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(0);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 4);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(0,0,0,0));
}

TEST(SensorDecompressorTest, ConstNegativIntValuesTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(-2);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(0);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 4);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(-2,-2,-2,-2));
}

TEST(SensorDecompressorTest, PositiveIntValuesPositiveDerivationTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 4);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(1,2,3,4));
}

TEST(SensorDecompressorTest, PositiveIntValuesNegativeDerivationTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(10);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-5);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 6);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(10,9,8,7,6,1));
}

TEST(SensorDecompressorTest, NegativeIntValuesPositiveDerivationTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(-10);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(5);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 6);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(-10,-9,-8,-7,-6,-1));

}

TEST(SensorDecompressorTest, NegativeIntValuesNegativeDerivationTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(-10);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-2);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-4);
  sensorPb.mutable_int_values_container()->add_values(-2);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 6);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(-10,-11,-13,-14,-18,-20));
}

TEST(SensorDecompressorTest, MixedIntValuesNegativeDerivationTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(3);
  sensorPb.mutable_int_values_container()->add_values(-2);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-3);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-2);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 6);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(3,1,0,-3,-4,-6));
}

TEST(SensorDecompressorTest, MixedIntValuesPositiveDerivationTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(-3);
  sensorPb.mutable_int_values_container()->add_values(2);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(2);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 6);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(-3,-1,0,1,1,3));
}

TEST(SensorDecompressorTest, PositiveIntValuesMixedDerivationTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-1);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 6);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(1,2,3,2,1,0));
}

TEST(SensorDecompressorTest, MixedIntValuesMixedDerivationTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(-3);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(3);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(-3);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 6);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(-3,-2,1,0,1,-2));

}

TEST(SensorDecompressorTest, MixedIntValuesMixedDerivationTest2) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(3);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-3);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(3);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 6);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(3,2,-1,0,-1,2));
}

TEST(SensorDecompressorTest, NegativeIntValuesMixedDerivationTest) {

  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(-4);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(2);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(-1);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 6);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(-4, -3, -1, -1, -1, -2));
}

TEST(SensorDecompressorTest, NegativeIntValuesMixedDerivationTest2) {
  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-4);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(2);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 6);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(-1, -5, -6, -4, -3, -2));
}

TEST(SensorDecompressorTest, PPGValuesTest) {
  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(2);
  sensorPb.mutable_int_values_container()->add_values(3);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(-2);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-1);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 15);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(1,2,4,7,8,9,7,6,7,6,5,4,3,2,1));
}

TEST(SensorDecompressorTest, ACCValuesTest) {
  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(299);
  sensorPb.mutable_int_values_container()->add_values(-299);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-201);
  sensorPb.mutable_int_values_container()->add_values(201);
  sensorPb.mutable_int_values_container()->add_values(0);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 15);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(1,1,1,2,1,1,300,1,1,1,2,1,-200,1,1));
}

TEST(SensorDecompressorTest, ACCNormValuesTest) {

  SensorPb sensorPb;
  sensorPb.mutable_double_values_container()->add_values(1.13);
  sensorPb.mutable_double_values_container()->add_values(1.1234);
  sensorPb.mutable_double_values_container()->add_values(1.2324);
  sensorPb.mutable_double_values_container()->add_values(2.234);
  sensorPb.mutable_double_values_container()->add_values(1.1243);
  sensorPb.mutable_double_values_container()->add_values(1.3245);
  sensorPb.mutable_double_values_container()->add_values(300.234);
  sensorPb.mutable_double_values_container()->add_values(1.234);
  sensorPb.mutable_double_values_container()->add_values(1.13);
  sensorPb.mutable_double_values_container()->add_values(1.6578);
  sensorPb.mutable_double_values_container()->add_values(2.456);
  sensorPb.mutable_double_values_container()->add_values(1.2143);
  sensorPb.mutable_double_values_container()->add_values(200.879);
  sensorPb.mutable_double_values_container()->add_values(1.72389);
  sensorPb.mutable_double_values_container()->add_values(1.124);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<DoubleValues>(*sensor.values).size(), 15);
  EXPECT_THAT(std::get<DoubleValues>(*sensor.values), ElementsAre(1.13,1.1234,1.2324,2.234,1.1243,1.3245,300.234,1.234,1.13,1.6578,2.456,1.2143,200.879,1.72389,1.124));
}

TEST(SensorDecompressorTest, ECGValuesTest) {
  SensorPb sensorPb;
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(2);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-2);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(-4);
  sensorPb.mutable_int_values_container()->add_values(34);
  sensorPb.mutable_int_values_container()->add_values(-36);
  sensorPb.mutable_int_values_container()->add_values(7);
  sensorPb.mutable_int_values_container()->add_values(0);
  sensorPb.mutable_int_values_container()->add_values(2);
  sensorPb.mutable_int_values_container()->add_values(1);
  sensorPb.mutable_int_values_container()->add_values(-1);
  sensorPb.mutable_int_values_container()->add_values(-2);

  Sensor sensor;
  SensorDecompressor::decompress(sensor, sensorPb);

  EXPECT_EQ(std::get<IntValues>(*sensor.values).size(), 15);
  EXPECT_THAT(std::get<IntValues>(*sensor.values), ElementsAre(0,2,3,2,0,0,-4,30,-6,1,1,3,4,3,1));
}
