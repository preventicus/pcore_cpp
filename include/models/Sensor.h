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

#ifndef PCORE_CPP_SENSOR_H
#define PCORE_CPP_SENSOR_H

#include <optional>
#include <variant>
#include <vector>
#include "models/Accelerometer.h"
#include "models/Electrocardiogram.h"
#include "models/OptionalVariant.h"
#include "models/Photoplethysmograph.h"
#include "models/Values.h"

namespace PCore {
  /**
   * @typedef SensorType
   * @brief The sensor type of a sensor: a photoplethysmograph, an accelerometer, an electrocardiogram or none.
   *
   * Writers must set a sensor type; only sensors of files written before pcore 2.1.0 may have none.
   */
  using SensorType = std::optional<std::variant<Accelerometer, Photoplethysmograph, Electrocardiogram> >;

  /**
   * @struct Sensor
   * @brief A sensor with its sensor type and one value per timestamp.
   *
   * A sensor is identified by its sensor type including all of its fields, not by its position.
   */
  struct Sensor {
    Values values = std::nullopt;
    SensorType type = std::nullopt;

    /**
     * @brief Checks whether the sensor type holds a value of type T.
     * @tparam T Accelerometer, Photoplethysmograph or Electrocardiogram.
     * @return true if the sensor type is set and of type T, false otherwise.
     */
    template <typename T>
    [[nodiscard]] bool typeHolds() const noexcept {
      return holds<T>(type);
    }

    /**
     * @brief Checks whether the values hold a value of type T.
     * @tparam T IntValues or DoubleValues.
     * @return true if the values are set and of type T, false otherwise.
     */
    template <typename T>
    [[nodiscard]] bool valuesHolds() const noexcept {
      return holds<T>(values);
    }

    /**
     * @brief Returns the number of values, regardless of whether they are integer or double values.
     * @return The number of values, 0 if no values are set.
     */
    [[nodiscard]] size_t numberOfValues() const noexcept {
      if (!values.has_value()) {
        return 0;
      }
      return std::visit([](const auto& v) { return v.size(); }, *values);
    }

    bool operator==(const Sensor& other) const { return values == other.values && type == other.type; }
    bool operator!=(const Sensor& other) const { return !(*this == other); }
  };

  /**
   * @typedef Sensors
   * @brief The sensors of a Data message. Their order is kept when compressing and decompressing.
   */
  using Sensors = std::vector<Sensor>;
}  // namespace PCore

#endif  // PCORE_CPP_SENSOR_H
