/*

Created by Steve Merschel 2026

Copyright © 2026 PREVENTICUS GmbH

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

#include "decompressor/SensorDecompressor.h"
#include "decompressor/AccelerometerDecompressor.h"
#include "decompressor/ElectrocardiogramDecompressor.h"
#include "decompressor/PhotoplethysmographDecompressor.h"

using namespace PCore;

void SensorDecompressor::decompress(Sensor& sensor, const SensorPb& sensorPb) {
  sensor.type = SensorDecompressor::decompressType(sensorPb);

  sensor.values = std::nullopt;
  if (sensorPb.has_int_values_container()) {
    const auto& valuesPb = sensorPb.int_values_container().values();
    sensor.values = SensorDecompressor::decompressIntValues(IntValues(valuesPb.begin(), valuesPb.end()));
  }
  if (sensorPb.has_double_values_container()) {
    const auto& valuesPb = sensorPb.double_values_container().values();
    sensor.values = SensorDecompressor::decompressDoubleValues(DoubleValues(valuesPb.begin(), valuesPb.end()));
  }
}

SensorType SensorDecompressor::decompressType(const SensorPb& sensorPb) noexcept {
  if (sensorPb.has_photoplethysmograph()) {
    Photoplethysmograph photoplethysmograph;
    PhotoplethysmographDecompressor::decompress(photoplethysmograph, sensorPb.photoplethysmograph());
    return photoplethysmograph;
  }
  if (sensorPb.has_accelerometer()) {
    Accelerometer accelerometer;
    AccelerometerDecompressor::decompress(accelerometer, sensorPb.accelerometer());
    return accelerometer;
  }
  if (sensorPb.has_electrocardiogram()) {
    Electrocardiogram electrocardiogram;
    ElectrocardiogramDecompressor::decompress(electrocardiogram, sensorPb.electrocardiogram());
    return electrocardiogram;
  }
  return std::nullopt;
}

IntValues SensorDecompressor::decompressIntValues(const IntValues& compressedValues) noexcept {
  IntValues values;
  values.reserve(compressedValues.size());
  // DecompressIntegerValues: cumulative sum of the differences, starting from zero.
  // Calculated unsigned, so that an overflow (excluded by the validation) wraps around instead of being undefined behaviour.
  uint64_t cumulativeSum = 0;
  for (const auto difference : compressedValues) {
    cumulativeSum += static_cast<uint64_t>(difference);
    values.push_back(static_cast<int64_t>(cumulativeSum));
  }
  return values;
}

DoubleValues SensorDecompressor::decompressDoubleValues(const DoubleValues& compressedValues) {
  // DecompressDoubleValues: double values are stored unchanged
  return compressedValues;
}
