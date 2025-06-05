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

#include "decompressor/AccelerometerDecompressor.h"
#include "decompressor/PhotoplethysmographDecompressor.h"
#include "decompressor/ElectrocardiogramDecompressor.h"
#include "decompressor/SensorDecompressor.h"
#include "models/Values.h"

using namespace PCore;

void SensorDecompressor::decompress(Sensor& sensor, const SensorPb& sensorPb) noexcept {

  if (sensorPb.has_photoplethysmograph()) {
    Photoplethysmograph photoplethysmograph;
    PhotoplethysmographDecompressor::decompress(photoplethysmograph, sensorPb.photoplethysmograph());
    sensor.type = photoplethysmograph;
  }

  if (sensorPb.has_accelerometer()) {
    Accelerometer accelerometer;
    AccelerometerDecompressor::decompress(accelerometer, sensorPb.accelerometer());
    sensor.type = accelerometer;
  }

  if (sensorPb.has_electrocardiogram()) {
    Electrocardiogram electrocardiogram;
    ElectrocardiogramDecompressor::decompress(electrocardiogram, sensorPb.electrocardiogram());
    sensor.type = electrocardiogram;
  }

  if (sensorPb.has_int_values_container()) {
    const auto valuesPb = sensorPb.int_values_container().values();
    const auto sizeValuesPb = valuesPb.size();
    IntValues values;
    values.resize(sizeValuesPb);
    values[0] = valuesPb[0];  // todo überprüfen ob es hier zu einen buffer overflow kommen kann und fixen/unittest
    for (int i = 1; i < sizeValuesPb; i++) {  // int i, since protobuf works internally with int
      values[i] = valuesPb[i] + values[i-1];
    }
    sensor.values = values;
  }

  if (sensorPb.has_double_values_container()) {
    const auto valuesPb = sensorPb.double_values_container().values();
    const auto sizeValuesPb = valuesPb.size();
    DoubleValues values;
    values.resize(sizeValuesPb);
    for (int i = 0; i < sizeValuesPb; i++) {  // int i, since protobuf works internally with int
      values[i] = valuesPb[i];
    }
    sensor.values = values;
  }
}