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

#include "decompressor/MetadataDecompressor.h"
#include "decompressor/DeviceDecompressor.h"
#include "decompressor/VersionDecompressor.h"

using namespace PCore;

void MetadataDecompressor::decompress(Metadata& metadata, const MetadataPb& metadataPb) {
  metadata.timezoneOffsetInMin = metadataPb.timezone_offset_min();
  metadata.pcoreVersion = std::nullopt;
  if (metadataPb.has_pcore_version()) {
    Version pcoreVersion;
    VersionDecompressor::decompress(pcoreVersion, metadataPb.pcore_version());
    metadata.pcoreVersion = pcoreVersion;
  }
  metadata.device = std::nullopt;
  if (metadataPb.has_device()) {
    Device device;
    DeviceDecompressor::decompress(device, metadataPb.device());
    metadata.device = device;
  }
  metadata.minReaderVersion = std::nullopt;
  if (metadataPb.has_min_reader_version()) {
    Version minReaderVersion;
    VersionDecompressor::decompress(minReaderVersion, metadataPb.min_reader_version());
    metadata.minReaderVersion = minReaderVersion;
  }
}
