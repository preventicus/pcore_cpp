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

#include "builder/MetadataBuilder.h"
#include "PcoreVersion.h"

using namespace PCore;

MetadataBuilder& MetadataBuilder::withTimezoneOffset(const TimezoneOffset offsetInMin) {
  timezoneOffsetInMin = offsetInMin;
  return *this;
}

MetadataBuilder& MetadataBuilder::withDeviceName(const DeviceName& name) {
  hasDevice = true;
  device.name = name;
  return *this;
}

MetadataBuilder& MetadataBuilder::withDeviceId(const DeviceId& id) {
  hasDevice = true;
  device.id = id;
  return *this;
}

MetadataBuilder& MetadataBuilder::withDeviceManufacturer(const DeviceManufacturer& manufacturer) {
  hasDevice = true;
  device.manufacturer = manufacturer;
  return *this;
}

MetadataBuilder& MetadataBuilder::withDeviceFirmwareVersion(const VersionMajor major, const VersionMinor minor, const VersionPatch patch) {
  hasDevice = true;
  deviceFirmwareVersion = Version{major, minor, patch};
  return *this;
}

Metadata MetadataBuilder::build() const {
  Metadata metadata;
  metadata.timezoneOffsetInMin = timezoneOffsetInMin;
  metadata.pcoreVersion = PcoreVersion::asVersion();
  metadata.minReaderVersion = PcoreMinReaderVersion::asVersion();
  if (hasDevice) {
    Device builtDevice = device;
    builtDevice.firmwareVersion = deviceFirmwareVersion;
    metadata.device = builtDevice;
  }
  return metadata;
}
