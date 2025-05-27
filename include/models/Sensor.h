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

#ifndef PCORE_CPP_SENSOR_H
#define PCORE_CPP_SENSOR_H

#include <optional>
#include <variant>
#include <vector>
#include "Accelerometer.h"
#include "Photoplethysmograph.h"
#include "Electrocardiogram.h"
#include "Values.h"

using namespace PCore;

namespace PCore {
  using SensorType = std::optional<std::variant<Accelerometer, Photoplethysmograph, Electrocardiogram> >;
  using Values = std::optional<std::variant<IntValues, DoubleValues> >;

  struct Sensor : private MultipleOptionalVariants {
    Values values = std::nullopt;
    SensorType type = std::nullopt;

    /**
     * @brief Check if the SensorType field holds a value of type T.
     *
     * This function checks if the SensorType field of the Sensor struct holds a value
     * and that value is of type T. If the SensorType field does not hold a value,
     * or if the value is not of type T, the function returns false. Otherwise, it returns true.
     *
     * @tparam T The type to check for. Variants: Accelerometer or Photoplethysmograph
     * @return true if the SensorType field holds a value of type T, false otherwise.
     */
    template <typename T>
    [[nodiscard]] bool typeHolds() const noexcept {
      return holds<T>(type);
    }

    /**
     * @brief Check if the Values field holds a value of type T.
     *
     * This function checks if the Values field of the Sensor struct holds a value
     * and that value is of type T. If the Values field does not hold a value,
     * or if the value is not of type T, the function returns false. Otherwise, it returns true.
     *
     * @tparam T The type to check for. Variants: IntValues or DoubleValues
     * @return true if the Values field holds a value of type T, false otherwise.
     */
    template <typename T>
    [[nodiscard]] bool valuesHolds() const noexcept {
      return holds<T>(values);
    }
  };

  using Sensors = std::vector<Sensor>;

};

#endif  // PCORE_CPP_SENSOR_H
