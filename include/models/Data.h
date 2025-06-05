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

#ifndef PCORE_CPP_DATA_H
#define PCORE_CPP_DATA_H

#include "CompressedTimestamps.h"
#include "Metadata.h"
#include "MultipleOptionalVariants.h"
#include "Sensor.h"
#include "UnixTimestamp.h"

using namespace PCore;

namespace PCore {
  using Timestamps = std::optional<std::variant<CompressedTimestamps, UnixTimestamps > >; // todo CompressedTimestamps kann entfernt werden

  /**
   * @struct Data
   * @brief Represents data comprising of a metadata and timestamps object as well as a sensors array.
   *
   * The Data struct is used to store and manipulate data. It consists of three components:
   * - metadata: Represents the metadata information.
   * - timestamps: Represents the timestamps information either as UnixTimestamps or as CompressedTimestamps
   * - sensors: Represents all sensor objects which encapsulate the sensor data
   *
   * The metadata component provides timezone offset and software version information
   */
  struct Data : private MultipleOptionalVariants {
    Metadata metadata = {};
    Timestamps timestamps = std::nullopt;
    Sensors sensors = {};

    /**
     * @brief Check if the Timestamps field holds a value of type T.
     *
     * This function checks if the Timestamps field of the Data struct holds a value
     * and that value is of type T. If the Timestamps field does not hold a value,
     * or if the value is not of type T, the function returns false. Otherwise, it returns true.
     *
     * @tparam T The type to check for. Variants: CompressedTimestamps or UnixTimestamps
     * @return true if the Timestamps field holds a value of type T, false otherwise.
     */
    template <typename T>
    [[nodiscard]] bool timestampsHolds() const noexcept {
      return holds<T>(timestamps);
    }
  };
}  // namespace PCore
#endif  // PCORE_CPP_DATA_H
