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

#ifndef PCORE_CPP_METADATABUILDER_H
#define PCORE_CPP_METADATABUILDER_H

#include "models/Metadata.h"

namespace PCore {
  /**
   * @class MetadataBuilder
   * @brief Builds Metadata step by step. The pcore version is set to PcoreVersion and the minimum reader version to
   * PcoreMinReaderVersion, as compressing would set them; the device is only set if a device property was given.
   */
  class MetadataBuilder {
   public:
    /**
     * @brief Sets the timezone offset.
     * @param offsetInMin The offset of the local time to UTC in minutes.
     * @return The builder for chaining.
     */
    MetadataBuilder& withTimezoneOffset(TimezoneOffset offsetInMin);

    /**
     * @brief Sets the name of the device.
     * @param name The name.
     * @return The builder for chaining.
     */
    MetadataBuilder& withDeviceName(const DeviceName& name);

    /**
     * @brief Sets the id of the device.
     * @param id The id.
     * @return The builder for chaining.
     */
    MetadataBuilder& withDeviceId(const DeviceId& id);

    /**
     * @brief Sets the manufacturer of the device.
     * @param manufacturer The manufacturer.
     * @return The builder for chaining.
     */
    MetadataBuilder& withDeviceManufacturer(const DeviceManufacturer& manufacturer);

    /**
     * @brief Sets the firmware version of the device.
     * @param major Major version number.
     * @param minor Minor version number.
     * @param patch Patch version number.
     * @return The builder for chaining.
     */
    MetadataBuilder& withDeviceFirmwareVersion(VersionMajor major, VersionMinor minor, VersionPatch patch);

    /**
     * @brief Returns the built metadata. If a device property was given, the device holds a firmware version (default 0.0.0).
     * @return The metadata.
     */
    [[nodiscard]] Metadata build() const;

   private:
    TimezoneOffset timezoneOffsetInMin = 0;
    Device device;
    Version deviceFirmwareVersion;
    bool hasDevice = false;
  };
}  // namespace PCore

#endif  // PCORE_CPP_METADATABUILDER_H
