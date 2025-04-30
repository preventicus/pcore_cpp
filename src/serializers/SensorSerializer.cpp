//
// Created by Steve Merschel on 30.04.25.
//

//todo überall Lizenz hinzufügen

#include "Exceptions.h"
#include "models/Values.h"
#include "serializers/AccelerometerSerializer.h"
#include "serializers/PhotoplethysmographSerializer.h"
#include "serializers/SensorSerializer.h"

using namespace PCore;

void SensorSerializer::serialize(SensorPb* sensorPb, const Sensor& sensor) {

  if (sensor.typeHolds<Photoplethysmograph>()) {
    auto* photoplethysmographPb = sensorPb->mutable_photoplethysmograph();
    PhotoplethysmographSerializer::serialize(photoplethysmographPb, std::get<Photoplethysmograph>(*sensor.type));
  }

  if (sensor.typeHolds<Accelerometer>()) {
    auto* accelerometerPb =sensorPb->mutable_accelerometer();
    AccelerometerSerializer::serialize(accelerometerPb, std::get<Accelerometer>(*sensor.type));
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
      const auto differences = values[i] - values[i - 1];
      intValuesContainerPb->add_values(differences);
    }
  }

  if (sensor.valuesHolds<DoubleValues>()) {
    const auto values = std::get<DoubleValues>(*sensor.values);
    const auto sizeValues = values.size();
    if (sizeValues == 0) {
      return;
    }
    auto* doubleValuesContainerPb = sensorPb->mutable_double_values_container();
    for (auto const doubleValue : values) {
      doubleValuesContainerPb->add_values(doubleValue);
    }
  }
}