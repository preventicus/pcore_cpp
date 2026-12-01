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

#ifndef PCORE_CPP_DEVICE_H
#define PCORE_CPP_DEVICE_H

#include <optional>
#include <string>
#include "models/Version.h"

namespace PCore {
  /**
   * @typedef DeviceName
   * @brief The (marketing) name of a device.
   */
  using DeviceName = std::string;

  /**
   * @typedef DeviceManufacturer
   * @brief The manufacturer of a device.
   */
  using DeviceManufacturer = std::string;

  /**
   * @typedef DeviceId
   * @brief The id of a device.
   */
  using DeviceId = std::string;

  /**
   * @struct Device
   * @brief The device that recorded the data.
   *
   * - name: The (marketing) name of the device.
   * - manufacturer: The manufacturer of the device.
   * - id: The id of the device.
   * - firmwareVersion: The firmware version of the device, if known.
   */
  struct Device {
    DeviceName name;
    DeviceManufacturer manufacturer;
    DeviceId id;
    std::optional<Version> firmwareVersion = std::nullopt;

    bool operator==(const Device& other) const { return name == other.name && manufacturer == other.manufacturer && id == other.id && firmwareVersion == other.firmwareVersion; }
    bool operator!=(const Device& other) const { return !(*this == other); }
  };
}  // namespace PCore

#endif  // PCORE_CPP_DEVICE_H
