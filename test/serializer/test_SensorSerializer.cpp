//
// Created by Steve Merschel on 06.05.25.
//

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "serializers/SensorSerializer.h"

using ::testing::ElementsAre;

TEST(SensorSerializerTest, ACCTest) {
  Sensor sensor;

  Accelerometer accelerometer;
  accelerometer.type = AccelerometerPb::TYPE_X_COORDINATE;
  sensor.type = accelerometer;
  
  sensor.values = IntValues{3, 4};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_FALSE(sensorPb.has_photoplethysmograph());
  EXPECT_TRUE(sensorPb.has_accelerometer());

  EXPECT_TRUE(sensorPb.has_int_values_container());
  EXPECT_FALSE(sensorPb.has_double_values_container());

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 2);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(3, 1));
}

TEST(SensorSerializerTest, PPGTest) {
  Sensor sensor;

  Photoplethysmograph photoplethysmograph;
  photoplethysmograph.light = Wavelength{100};
  sensor.type = photoplethysmograph;

  sensor.values = DoubleValues{3.1234, 4.1234};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_TRUE(sensorPb.has_photoplethysmograph());
  EXPECT_FALSE(sensorPb.has_accelerometer());

  EXPECT_FALSE(sensorPb.has_int_values_container());
  EXPECT_TRUE(sensorPb.has_double_values_container());

  EXPECT_EQ(sensorPb.double_values_container().values_size(), 2);
  EXPECT_THAT(sensorPb.double_values_container().values(), ElementsAre(3.1234, 4.1234));
}

TEST(SensorSerializerTest, MaxValueTest) {
  Sensor sensor;
  sensor.values = IntValues {INT32_MAX, INT32_MAX, 0, INT32_MAX, INT32_MIN, INT32_MAX};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(INT32_MAX, 0, -INT32_MAX, INT32_MAX, static_cast<int64_t>(INT32_MIN)-static_cast<int64_t>(INT32_MAX), static_cast<int64_t>(INT32_MAX)-static_cast<int64_t>(INT32_MIN) ));
}

TEST(SensorSerializerTest, EmptyIntValuesTest) {
  Sensor sensor;
  sensor.values = IntValues{};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 0);
}

TEST(SensorSerializerTest, OneIntValuesTest) {
  Sensor sensor;
  sensor.values = IntValues{1};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 1);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(1));
}

TEST(SensorSerializerTest, SingleZeroIntValueTest) {
  Sensor sensor;
  sensor.values = IntValues{0};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 1);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(0));
}

TEST(SensorSerializerTest, SingleNegativeIntValueTest) {
  Sensor sensor;
  sensor.values = IntValues{-42};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 1);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(-42));
}

TEST(SensorSerializerTest, ConstPositiveIntValuesTest) {
  Sensor sensor;
  sensor.values = IntValues{1,1,1,1};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 4);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(1,0,0,0));
}

TEST(SensorSerializerTest, ConstZeroIntValuesTest) {
  Sensor sensor;
  sensor.values = IntValues{0,0,0,0};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 4);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(0,0,0,0));
}

TEST(SensorSerializerTest, ConstNegativIntValuesTest) {
  Sensor sensor;
  sensor.values = IntValues{-2,-2,-2,-2};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 4);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(-2,0,0,0));
}

TEST(SensorSerializerTest, PositiveIntValuesPositiveDerivationTest) {
  Sensor sensor;
  sensor.values = IntValues{1,2,3,4};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 4);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(1,1,1,1));
}

TEST(SensorSerializerTest, PositiveIntValuesNegativeDerivationTest) {
  Sensor sensor;
  sensor.values = IntValues {10,9,8,7,6,1};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 6);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(10,-1,-1,-1,-1,-5));
}

TEST(SensorSerializerTest, NegativeIntValuesPositiveDerivationTest) {
  Sensor sensor;
  sensor.values = IntValues {-10,-9,-8,-7,-6,-1};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);


  EXPECT_EQ(sensorPb.int_values_container().values_size(), 6);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(-10,1,1,1,1,5));
}

TEST(SensorSerializerTest, NegativeIntValuesNegativeDerivationTest) {
  Sensor sensor;
  sensor.values = IntValues {-10,-11,-13,-14,-18,-20};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 6);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(-10,-1,-2,-1,-4,-2));
}

TEST(SensorSerializerTest, MixedIntValuesNegativeDerivationTest) {
  Sensor sensor;
  sensor.values = IntValues {3,1,0,-3,-4,-6};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 6);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(3,-2,-1,-3,-1,-2));
}

TEST(SensorSerializerTest, MixedIntValuesPositiveDerivationTest) {
  Sensor sensor;
  sensor.values = IntValues {-3,-1,0,1,1,3};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 6);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(-3,2,1,1,0,2));
}

TEST(SensorSerializerTest, PositiveIntValuesMixedDerivationTest) {
  Sensor sensor;
  sensor.values = IntValues {1,2,3,2,1,0};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 6);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(1,1,1,-1,-1,-1));
}

TEST(SensorSerializerTest, MixedIntValuesmixedDerivationTest) {
  Sensor sensor;
  sensor.values = IntValues {-3,-2,1,0,1,-2};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 6);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(-3,1,3,-1,1,-3));
}

TEST(SensorSerializerTest, MixedIntValuesmixedDerivationTest2) {
  Sensor sensor;
  sensor.values = IntValues {3,2,-1,0,-1,2};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);
  
  EXPECT_EQ(sensorPb.int_values_container().values_size(), 6);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(3,-1,-3,1,-1,3));
}

TEST(SensorSerializerTest, NegativeIntValuesMixedDerivationTest) {
  Sensor sensor;
  sensor.values = IntValues {-4, -3, -1, -1, -1, -2};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);
  
  EXPECT_EQ(sensorPb.int_values_container().values_size(), 6);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(-4,1,2,0,0,-1));
}

TEST(SensorSerializerTest, NegativeIntValuesMixedDerivationTest2) {
  Sensor sensor;
  sensor.values = IntValues {-1, -5, -6, -4, -3, -2};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 6);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(-1,-4,-1,2,1,1));
}

TEST(SensorSerializerTest, PPGValuesTest) {
  Sensor sensor;
  sensor.values = IntValues {1,2,4,7,8,9,7,6,7,6,5,4,3,2,1};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 15);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(1,1,2,3,1,1,-2,-1,1,-1,-1,-1,-1,-1,-1));
}

TEST(SensorSerializerTest, ACCValuesTest) {
  Sensor sensor;
  sensor.values = IntValues {1,1,1,2,1,1,300,1,1,1,2,1,-200,1,1};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 15);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(1,0,0,1,-1,0,299,-299,0,0,1,-1,-201,201,0));
}

TEST(SensorSerializerTest, ACCNormValuesTest) {
  Sensor sensor;
  sensor.values = DoubleValues{1.13,1.1234,1.2324,2.234,1.1243,1.3245,300.234,1.234,1.13,1.6578,2.456,1.2143,200.879,1.72389,1.124};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.double_values_container().values_size(), 15);
  EXPECT_THAT(sensorPb.double_values_container().values(), ElementsAre(1.13,1.1234,1.2324,2.234,1.1243,1.3245,300.234,1.234,1.13,1.6578,2.456,1.2143,200.879,1.72389,1.124));
}

TEST(SensorSerializerTest, ECGValuesTest) {
  Sensor sensor;
  sensor.values = IntValues {0,2,3,2,0,0,-4,30,-6,1,1,3,4,3,1};

  SensorPb sensorPb;
  SensorSerializer::serialize(&sensorPb, sensor);

  EXPECT_EQ(sensorPb.int_values_container().values_size(), 15);
  EXPECT_THAT(sensorPb.int_values_container().values(), ElementsAre(0,2,1,-1,-2,0,-4,34,-36,7,0,2,1,-1,-2));
}
