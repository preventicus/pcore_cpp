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

#ifndef PCORE_CPP_PHOTOPLETHYSMOGRAPH_H
#define PCORE_CPP_PHOTOPLETHYSMOGRAPH_H

#include <cstdint>
#include <optional>
#include <variant>
#include "ProtobufDefinitions.h"
#include "models/Channel.h"
#include "models/OptionalVariant.h"

namespace PCore {
  /**
   * @typedef Color
   * @brief The protobuf enum Data.Sensor.Photoplethysmograph.Color: the color channel of a camera-based PPG.
   */
  using Color = com::preventicus::pcore::Data_Sensor_Photoplethysmograph_Color;

  /**
   * @typedef Wavelength
   * @brief The wavelength of the LED of an LED-based PPG in nanometers; valid range: 350..1000 (inclusive).
   */
  using Wavelength = uint32_t;

  /**
   * @typedef Light
   * @brief The light of a photoplethysmograph: a wavelength (LED-based) or a color (camera-based). It must be set.
   */
  using Light = std::optional<std::variant<Wavelength, Color> >;

  /**
   * @struct Photoplethysmograph
   * @brief A photoplethysmograph sensor, identified by its light and its channel.
   */
  struct Photoplethysmograph {
    Light light = std::nullopt;
    Channel channel = 0;

    /**
     * @brief Checks whether the light holds a value of type T.
     * @tparam T Wavelength or Color.
     * @return true if the light is set and of type T, false otherwise.
     */
    template <typename T>
    [[nodiscard]] bool lightHolds() const noexcept {
      return holds<T>(light);
    }

    bool operator==(const Photoplethysmograph& other) const noexcept { return light == other.light && channel == other.channel; }
    bool operator!=(const Photoplethysmograph& other) const noexcept { return !(*this == other); }
  };
}  // namespace PCore

#endif  // PCORE_CPP_PHOTOPLETHYSMOGRAPH_H
