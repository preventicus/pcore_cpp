//
// Created by Steve Merschel on 30.04.25.
//

//todo überall Lizenz hinzufügen

#include "compressor/SensorCompressor.h"
#include "Exceptions.h"
#include "models/Values.h"
#include "compressor/AccelerometerCompressor.h"
#include "compressor/PhotoplethysmographCompressor.h"

using namespace PCore;

void SensorCompressor::compress(SensorPb* sensorPb, const Sensor& sensor) {

  if (sensor.typeHolds<Photoplethysmograph>()) {
    auto* photoplethysmographPb = sensorPb->mutable_photoplethysmograph();
    PhotoplethysmographCompressor::compress(photoplethysmographPb, std::get<Photoplethysmograph>(*sensor.type));
  }

  if (sensor.typeHolds<Accelerometer>()) {
    auto* accelerometerPb =sensorPb->mutable_accelerometer();
    AccelerometerCompressor::compress(accelerometerPb, std::get<Accelerometer>(*sensor.type));
  }

  if (sensor.valuesHolds<IntValues>()) {
    const auto values = std::get<IntValues>(*sensor.values);
    const auto sizeValues = values.size();
    if (sizeValues == 0) {
      return;
    }
    auto* intValuesContainerPb = sensorPb->mutable_int_values_container();
    intValuesContainerPb->add_values(values[0]);
    for (size_t i = 1; i < sizeValues; i++) {
      const auto difference = values[i] - values[i - 1];
      intValuesContainerPb->add_values(difference);
    }
  }

  if (sensor.valuesHolds<DoubleValues>()) {
    const auto values = std::get<DoubleValues>(*sensor.values);
    if (values.empty()) {
      return;
    }
    auto* doubleValuesContainerPb = sensorPb->mutable_double_values_container();
    for (auto const doubleValue : values) {
      doubleValuesContainerPb->add_values(doubleValue);
    }
  }
}