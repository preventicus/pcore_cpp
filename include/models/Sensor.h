/*

Created by Steve Merschel 2023

Copyright © 2023 PREVENTICUS GmbH

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice,
   this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its contributors
   may be used to endorse or promote products derived from this software
without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*/

#ifndef PCORE_CPP_SENSOR_H
#define PCORE_CPP_SENSOR_H

#include <optional>
#include <variant>
#include <vector>
#include "Accelerometer.h"
#include "CompressedTimestamps.h"
#include "Photoplethysmograph.h"
#include "UnixTimestamp.h"
#include "MultipleOptionalVariants.h"

using namespace PCore;

namespace PCore {
  using timestamps = std::optional<std::variant<unixTimestamps, CompressedTimestamps> >;
  using photoplethysmographs = std::vector<Photoplethysmograph>;
  using accelerometers = std::vector<Accelerometer>;
  using channels = std::optional<std::variant<accelerometers, photoplethysmographs> >;
  using significantDigits = uint32_t;

  /**
   * @class Sensor
   * @brief The Sensor class represents a sensor with optional timestamps, channels, and significant digits.
   * @inherit MultipleOptionalVariants
   *
   * This holds all channels from all sensors with the same timestamp basis.
   * The significantDigits are used to represent the values as integers.
   *
   */
  struct Sensor: public MultipleOptionalVariants{
    timestamps timestamps = std::nullopt;
    channels channels = std::nullopt;
    significantDigits significantDigits = 0;

    /**
     * @brief Check if the timestamps field holds a value of type T.
     *
     * This function checks if the timestamps field of the Sensor struct holds a value
     * and that value is of type T. If the timestamps field does not hold a value,
     * or if the value is not of type T, the function returns false. Otherwise, it returns true.
     *
     * @tparam T The type to check for.
     * @return true if the timestamps field holds a value of type T, false otherwise.
     */
    template <typename T>
    [[nodiscard]] bool timestampsHolds() const noexcept {
      return holds<T>(timestamps);
    }

    /**
     * @brief Check if the channels field holds a value of type T.
     *
     * This function checks if the channels field of the Sensor struct holds a value
     * and that value is of type T. If the channels field does not hold a value,
     * or if the value is not of type T, the function returns false. Otherwise, it returns true.
     *
     * @tparam T The type to check for. Variants: accelerometers or photoplethysmographs.
     * @return true if the channels field holds a value of type T, false otherwise.
     */
    template <typename T>
    [[nodiscard]] bool channelsHolds() const noexcept {
      return holds<T>(channels);
    }

  };
}  // namespace PCore

#endif  // PCORE_CPP_SENSOR_H