/*

Created by Steve Merschel 2025

Copyright © 2025 PREVENTICUS GmbH

Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice,
   this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its contributors
   may be used to endorse or promote products derived from this software without
   specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*/

#include "compressor/SensorCompressor.h"
#include "Exceptions.h"
#include "models/Values.h"
#include "compressor/AccelerometerCompressor.h"
#include "compressor/PhotoplethysmographCompressor.h"
#include "compressor/ElectrocardiogramCompressor.h"

using namespace PCore;

void SensorCompressor::compress(SensorPb* sensorPb, const Sensor& sensor) noexcept {

  if (sensor.typeHolds<Photoplethysmograph>()) {
    auto* photoplethysmographPb = sensorPb->mutable_photoplethysmograph();
    PhotoplethysmographCompressor::compress(photoplethysmographPb, std::get<Photoplethysmograph>(*sensor.type));
  }

  if (sensor.typeHolds<Accelerometer>()) {
    auto* accelerometerPb =sensorPb->mutable_accelerometer();
    AccelerometerCompressor::compress(accelerometerPb, std::get<Accelerometer>(*sensor.type));
  }

  if (sensor.typeHolds<Electrocardiogram>()) {
    auto* electrocardiogramPb =sensorPb->mutable_electrocardiogram();
    ElectrocardiogramCompressor::compress(electrocardiogramPb, std::get<Electrocardiogram>(*sensor.type));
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
    for (const auto doubleValue : values) {
      doubleValuesContainerPb->add_values(doubleValue);
    }
  }
}