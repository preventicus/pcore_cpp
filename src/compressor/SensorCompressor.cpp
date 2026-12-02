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

#include "compressor/SensorCompressor.h"
#include "compressor/AccelerometerCompressor.h"
#include "compressor/ElectrocardiogramCompressor.h"
#include "compressor/PhotoplethysmographCompressor.h"

using namespace PCore;

namespace {
  /*
   * The algorithms CompressIntegerValues and CompressDoubleValues of the pcore specification. They hand every stored value
   * to append, so that compress writes them directly into the protobuf message and compressIntValues/compressDoubleValues
   * into a vector, without a copy in between and with the same code.
   */
  template <typename Append>
  void forEachCompressedIntValue(const IntValues& values, Append append) {
    if (values.empty()) {
      return;
    }
    // the first value is stored as difference to zero
    append(values[0]);
    for (size_t i = 1; i < values.size(); i++) {
      // calculated unsigned, so that an overflow (excluded by the validation) wraps around instead of being undefined behavior
      append(static_cast<int64_t>(static_cast<uint64_t>(values[i]) - static_cast<uint64_t>(values[i - 1])));
    }
  }

  template <typename Append>
  void forEachCompressedDoubleValue(const DoubleValues& values, Append append) {
    // double values are stored unchanged
    for (const double value : values) {
      append(value);
    }
  }
}  // namespace

void SensorCompressor::compress(SensorPb* sensorPb, const Sensor& sensor) {
  sensorPb->Clear();
  if (sensor.typeHolds<Photoplethysmograph>()) {
    PhotoplethysmographCompressor::compress(sensorPb->mutable_photoplethysmograph(), std::get<Photoplethysmograph>(*sensor.type));
  }
  if (sensor.typeHolds<Accelerometer>()) {
    AccelerometerCompressor::compress(sensorPb->mutable_accelerometer(), std::get<Accelerometer>(*sensor.type));
  }
  if (sensor.typeHolds<Electrocardiogram>()) {
    ElectrocardiogramCompressor::compress(sensorPb->mutable_electrocardiogram(), std::get<Electrocardiogram>(*sensor.type));
  }

  if (sensor.valuesHolds<IntValues>()) {
    const auto& values = std::get<IntValues>(*sensor.values);
    auto* valuesPb = sensorPb->mutable_int_values_container()->mutable_values();
    valuesPb->Reserve(static_cast<int>(values.size()));  // the validation limits the number of values to int
    forEachCompressedIntValue(values, [valuesPb](const int64_t difference) { valuesPb->AddAlreadyReserved(difference); });
  }
  if (sensor.valuesHolds<DoubleValues>()) {
    const auto& values = std::get<DoubleValues>(*sensor.values);
    auto* valuesPb = sensorPb->mutable_double_values_container()->mutable_values();
    valuesPb->Reserve(static_cast<int>(values.size()));
    forEachCompressedDoubleValue(values, [valuesPb](const double value) { valuesPb->AddAlreadyReserved(value); });
  }
}

IntValues SensorCompressor::compressIntValues(const IntValues& values) {
  IntValues compressedValues;
  compressedValues.reserve(values.size());
  forEachCompressedIntValue(values, [&compressedValues](const int64_t difference) { compressedValues.push_back(difference); });
  return compressedValues;
}

DoubleValues SensorCompressor::compressDoubleValues(const DoubleValues& values) {
  DoubleValues compressedValues;
  compressedValues.reserve(values.size());
  forEachCompressedDoubleValue(values, [&compressedValues](const double value) { compressedValues.push_back(value); });
  return compressedValues;
}
