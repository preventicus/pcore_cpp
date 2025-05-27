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

#include <numeric>
#include "decompressor/TimestampsDecompressor.h"

using namespace PCore;

void TimestampsDecompressor::decompress(UnixTimestamps& unixTimestamps, const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept {
  auto currentUnixTimestampInMsPb = compressedTimestampsContainerPb.first_unix_timestamp_ms();
  const auto& outerSectionsDurationsInMsPb = compressedTimestampsContainerPb.outer_sections_durations_ms();
  const auto& innerSectionsDurationsInMsPb = compressedTimestampsContainerPb.inner_sections_durations_ms();
  const auto& sectionsSizesPb = compressedTimestampsContainerPb.sections_sizes();
  const auto numberOfUnixTimestamps = std::accumulate(sectionsSizesPb.begin(), sectionsSizesPb.end(), static_cast<size_t>(0));
  unixTimestamps.reserve(numberOfUnixTimestamps);
  for (int i = 0; i < sectionsSizesPb.size(); i++) {  // int i, since protobuf works internally with int
    currentUnixTimestampInMsPb += outerSectionsDurationsInMsPb[i];
    for (size_t j = 0; j < sectionsSizesPb[i]; j++) {
      unixTimestamps.emplace_back(currentUnixTimestampInMsPb + j * innerSectionsDurationsInMsPb[i]);
    }
  }
}
