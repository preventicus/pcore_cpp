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

void TimestampsCompressor::compress(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const UnixTimestamps& unixTimestamps) {
  compressedTimestampsContainerPb->Clear();
  if (unixTimestamps.empty()) {
    return;
  }
  // the validation guarantees that the timestamps are not negative and that every value fits into its protobuf type
  compressedTimestampsContainerPb->set_first_unix_timestamp_ms(static_cast<uint64_t>(unixTimestamps[0]));
  // written directly into the message, without the lists of compress(const UnixTimestamps&)
  TimestampsCompressor::forEachSection(unixTimestamps, [compressedTimestampsContainerPb](const uint64_t sectionSize, const int64_t outerSectionDurationInMs, const int64_t innerSectionDurationInMs) {
    compressedTimestampsContainerPb->add_outer_sections_durations_ms(static_cast<uint32_t>(outerSectionDurationInMs));
    compressedTimestampsContainerPb->add_inner_sections_durations_ms(static_cast<uint32_t>(innerSectionDurationInMs));
    compressedTimestampsContainerPb->add_sections_sizes(static_cast<uint32_t>(sectionSize));
  });
}

CompressedTimestamps TimestampsCompressor::compress(const UnixTimestamps& unixTimestamps) {
  CompressedTimestamps compressedTimestamps;
  if (unixTimestamps.empty()) {
    return compressedTimestamps;
  }
  compressedTimestamps.firstUnixTimestampInMs = unixTimestamps[0];
  TimestampsCompressor::forEachSection(unixTimestamps, [&compressedTimestamps](const uint64_t sectionSize, const int64_t outerSectionDurationInMs, const int64_t innerSectionDurationInMs) {
    compressedTimestamps.sectionsSizes.push_back(sectionSize);
    compressedTimestamps.outerSectionsDurationsInMs.push_back(outerSectionDurationInMs);
    compressedTimestamps.innerSectionsDurationsInMs.push_back(innerSectionDurationInMs);
  });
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
