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

#ifndef PCORE_CPP_ACCELEROMETER_H
#define PCORE_CPP_ACCELEROMETER_H

#include "ProtobufDefinitions.h"
#include "models/Channel.h"

namespace PCore {
  /**
   * @typedef AccelerometerType
   * @brief The protobuf enum Data.Sensor.Accelerometer.Type (x, y or z coordinate or the Euclidean differences norm).
   */
  using AccelerometerType = com::preventicus::pcore::Data_Sensor_Accelerometer_Type;

  /**
   * @struct Accelerometer
   * @brief An accelerometer sensor, identified by its type and its channel.
   *
   * - type: The kind of values; TYPE_UNSPECIFIED is not allowed.
   * - channel: Distinguishes several accelerometers of the same type (e.g. different devices or body positions).
   */
  struct Accelerometer {
    AccelerometerType type = AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_UNSPECIFIED;
    Channel channel = 0;

    bool operator==(const Accelerometer& other) const noexcept { return type == other.type && channel == other.channel; }
    bool operator!=(const Accelerometer& other) const noexcept { return !(*this == other); }
  };
}  // namespace PCore

#endif  // PCORE_CPP_ACCELEROMETER_H
