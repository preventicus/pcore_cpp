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

#include "compressor/TimestampsCompressor.h"

using namespace PCore;

namespace {
  /*
   * Returns later - earlier. Calculated unsigned, so that an overflow (excluded by the validation, whose rules 3 and 4
   * guarantee strictly increasing, non-negative timestamps) wraps around instead of being undefined behavior. For every
   * difference that fits into int64, also a negative one, the result is the same as in signed arithmetic.
   */
  int64_t differenceInMs(const UnixTimestamp later, const UnixTimestamp earlier) noexcept {
    return static_cast<int64_t>(static_cast<uint64_t>(later) - static_cast<uint64_t>(earlier));
  }
}  // namespace

void TimestampsCompressor::compress(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const UnixTimestamps& unixTimestamps) {
  compressedTimestampsContainerPb->Clear();
  const auto compressedTimestamps = TimestampsCompressor::compress(unixTimestamps);
  if (compressedTimestamps.sectionsSizes.empty()) {
    return;
  }
  // the validation guarantees that the timestamps are not negative and that every value fits into its protobuf type
  compressedTimestampsContainerPb->set_first_unix_timestamp_ms(static_cast<uint64_t>(compressedTimestamps.firstUnixTimestampInMs));
  for (size_t k = 0; k < compressedTimestamps.sectionsSizes.size(); k++) {
    compressedTimestampsContainerPb->add_outer_sections_durations_ms(static_cast<uint32_t>(compressedTimestamps.outerSectionsDurationsInMs[k]));
    compressedTimestampsContainerPb->add_inner_sections_durations_ms(static_cast<uint32_t>(compressedTimestamps.innerSectionsDurationsInMs[k]));
    compressedTimestampsContainerPb->add_sections_sizes(static_cast<uint32_t>(compressedTimestamps.sectionsSizes[k]));
  }
}

CompressedTimestamps TimestampsCompressor::compress(const UnixTimestamps& unixTimestamps) {
  CompressedTimestamps compressedTimestamps;

  const auto sectionStartIdxs = TimestampsCompressor::findSectionIdxs(unixTimestamps);
  if (sectionStartIdxs.empty()) {
    return compressedTimestamps;
  }

  compressedTimestamps.firstUnixTimestampInMs = unixTimestamps[0];
  // each section ends where the next one starts, the last one at the end of the list
  SectionIdxs sectionEndIdxs(sectionStartIdxs.begin() + 1, sectionStartIdxs.end());
  sectionEndIdxs.push_back(unixTimestamps.size());
  // the first section is its own predecessor, so its outer section duration is 0
  SectionIdx previousStartIdx = 0;
  for (size_t k = 0; k < sectionStartIdxs.size(); k++) {
    const auto startIdx = sectionStartIdxs[k];
    const auto sectionSize = sectionEndIdxs[k] - startIdx;

    compressedTimestamps.sectionsSizes.push_back(sectionSize);
    compressedTimestamps.outerSectionsDurationsInMs.push_back(differenceInMs(unixTimestamps[startIdx], unixTimestamps[previousStartIdx]));
    compressedTimestamps.innerSectionsDurationsInMs.push_back(sectionSize > 1 ? differenceInMs(unixTimestamps[startIdx + 1], unixTimestamps[startIdx]) : 0);
    previousStartIdx = startIdx;
  }

  return compressedTimestamps;
}

SectionIdxs TimestampsCompressor::findSectionIdxs(const UnixTimestamps& unixTimestamps) {
  SectionIdxs sectionIdxs;
  if (unixTimestamps.empty()) {
    return sectionIdxs;
  }
  int64_t referenceTimeDurationInMs = 0;
  bool isNewSection = true;
  sectionIdxs.push_back(0);
  for (size_t i = 1; i < unixTimestamps.size(); i++) {
    const int64_t timeDurationInMs = differenceInMs(unixTimestamps[i], unixTimestamps[i - 1]);
    if (isNewSection) {
      referenceTimeDurationInMs = timeDurationInMs;
      isNewSection = false;
    }
    if (timeDurationInMs != referenceTimeDurationInMs) {
      sectionIdxs.push_back(i);
      isNewSection = true;
    }
  }
  return sectionIdxs;
}
