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

#ifndef PCORE_CPP_METADATA_H
#define PCORE_CPP_METADATA_H

#include <cstdint>
#include <optional>
#include "models/Device.h"
#include "models/Version.h"

namespace PCore {
  /**
   * @typedef TimezoneOffset
   * @brief Offset of the local time of the recording to UTC in minutes, e.g. 60 for UTC+01:00 and -300 for UTC-05:00.
   *
   * Valid values are between -720 and 840 (inclusive). The offset does not modify the stored timestamps.
   */
  using TimezoneOffset = int32_t;

  /**
   * @struct Metadata
   * @brief The global data of a Data message.
   *
   * - timezoneOffsetInMin: The timezone offset of the recording in minutes.
   * - pcoreVersion: The version of the pcore specification that the writer implements. When compressing, it is always set to
   *   PcoreVersion; data of a newer version is not compressed (version rule).
   * - device: The device that recorded the data, if known.
   * - minReaderVersion: The oldest version of the pcore specification whose implementations read the data, unset in data
   *   written before version 2.2.0. When compressing, it is always set to PcoreMinReaderVersion.
   */
  struct Metadata {
    TimezoneOffset timezoneOffsetInMin = 0;
    std::optional<Version> pcoreVersion = std::nullopt;
    std::optional<Device> device = std::nullopt;
    std::optional<Version> minReaderVersion = std::nullopt;

    bool operator==(const Metadata& other) const {
      return timezoneOffsetInMin == other.timezoneOffsetInMin && pcoreVersion == other.pcoreVersion && device == other.device && minReaderVersion == other.minReaderVersion;
    }
    bool operator!=(const Metadata& other) const { return !(*this == other); }
  };
}  // namespace PCore

#endif  // PCORE_CPP_METADATA_H
