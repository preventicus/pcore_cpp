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

#include "decompressor/TimestampsDecompressor.h"

using namespace PCore;

UnixTimestamps TimestampsDecompressor::decompress(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) {
  UnixTimestamps unixTimestamps;
  TimestampsDecompressor::decompress(unixTimestamps, compressedTimestampsContainerPb);
  return unixTimestamps;
}

void TimestampsDecompressor::decompress(UnixTimestamps& unixTimestamps, const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) {
  const auto& outerSectionsDurationsInMs = compressedTimestampsContainerPb.outer_sections_durations_ms();
  const auto& innerSectionsDurationsInMs = compressedTimestampsContainerPb.inner_sections_durations_ms();
  const auto& sectionsSizes = compressedTimestampsContainerPb.sections_sizes();

  unixTimestamps.clear();
  unixTimestamps.reserve(TimestampsDecompressor::numberOfUnixTimestamps(compressedTimestampsContainerPb));

  // Calculated unsigned: the validation guarantees that every timestamp fits into int64.
  uint64_t currentUnixTimestampInMs = compressedTimestampsContainerPb.first_unix_timestamp_ms();
  for (int i = 0; i < sectionsSizes.size(); i++) {  // int i, since protobuf works internally with int
    currentUnixTimestampInMs += outerSectionsDurationsInMs[i];
    const uint64_t sectionSize = sectionsSizes[i];
    const uint64_t innerSectionDurationInMs = innerSectionsDurationsInMs[i];
    for (uint64_t j = 0; j < sectionSize; j++) {
      unixTimestamps.push_back(static_cast<UnixTimestamp>(currentUnixTimestampInMs + j * innerSectionDurationInMs));
    }
  }
}

uint64_t TimestampsDecompressor::numberOfUnixTimestamps(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept {
  uint64_t numberOfUnixTimestamps = 0;
  for (const uint32_t sectionSize : compressedTimestampsContainerPb.sections_sizes()) {
    numberOfUnixTimestamps += sectionSize;
  }
  return numberOfUnixTimestamps;
}
