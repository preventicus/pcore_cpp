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

#ifndef PCORE_CPP_METADATA_H
#define PCORE_CPP_METADATA_H

#include "Version.h"
#include "Device.h"
#include <optional>

using namespace PCore;

namespace PCore {

  /**
   * @typedef TimezoneOffset
   * @brief Alias for the data type int32_t used to represent the timezone offset in minutes.
   *
   * The `TimezoneOffset` type is an 32-bit integer that represents the timezone offset in minutes.
   * The value can only between -720 and 840.
   */
  using TimezoneOffset = int32_t;

  /**
   * @struct Metadata
   * @brief Represents a metadata containing timezone offset and software version information, as well as information about the device.
   *
   * The Metadata struct is used to store and manipulate metadata information. It has three components:
   * - timezoneOffsetInMin: Represents the timezone offset in minutes from UTC.
   * - pcoreVersion: Represents the software version.
   * - device: Represents the device information.
   *
   * The timezoneOffsetInMin component is represented as a signed 32-bit integer.
   * The pcoreVersion component is represented as a struct of type Version.
   * The device component is represented as a struct of type Device.
   */
  struct Metadata {
    TimezoneOffset timezoneOffsetInMin = 0;
    std::optional<Version> pcoreVersion = std::nullopt;
    Device device = {};
  };
}  // namespace PCore

#endif  // PCORE_CPP_METADATA_H
