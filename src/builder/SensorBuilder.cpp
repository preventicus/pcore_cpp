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

#include "builder/SensorBuilder.h"
#include <utility>

using namespace PCore;

SensorBuilder& SensorBuilder::withIntValues(IntValues values) & {
  sensor.values = std::move(values);
  return *this;
}

SensorBuilder& SensorBuilder::withDoubleValues(DoubleValues values) & {
  sensor.values = std::move(values);
  return *this;
}

SensorBuilder& SensorBuilder::withPhotoplethysmographColor(const Color color, const Channel channel) & {
  sensor.type = Photoplethysmograph{color, channel};
  return *this;
}

SensorBuilder& SensorBuilder::withPhotoplethysmographWavelength(const Wavelength wavelengthNm, const Channel channel) & {
  sensor.type = Photoplethysmograph{wavelengthNm, channel};
  return *this;
}

SensorBuilder& SensorBuilder::withAccelerometerType(const AccelerometerType type, const Channel channel) & {
  sensor.type = Accelerometer{type, channel};
  return *this;
}

SensorBuilder& SensorBuilder::withElectrocardiogramChannel(const Channel channel) & {
  sensor.type = Electrocardiogram{channel};
  return *this;
}

Sensor SensorBuilder::build() const& {
  return sensor;
}

Sensor SensorBuilder::build() && {
  return std::move(sensor);
}
