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

#include "compressor/TimestampsCompressor.h"

using namespace PCore;

void TimestampsCompressor::compress(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const UnixTimestamps& unixTimestamps) {

  const auto sectionIdxs = TimestampsCompressor::findSectionIdxs(unixTimestamps);
  const auto numberOfSection = sectionIdxs.size();

  /*
   * SectionIdxs.size = 0 -> no Timestamps are included
                               return default Values for not set section
   * SectionIdxs.size = 1 -> case 1 : just one section with one timestamps
                               return firstUnixTimestampInMs, outerSectionsDurationsInMs = {0}, innerSectionsDurationsInMs = {0}
   *                         case 2 : one section with certain amount of timestamps with same time duration
                               return firstUnixTimestampInMs, outerSectionsDurationsInMs = {0}, innerSectionsDurationsInMs with one value
   (BestCase)
   * SectionIdxs.size > 1 -> case 1: normal condition (Last section hold at least 2 timestamps)
                               return calculated compressed timestamps
   *                         case 2: the last section hold just one timestamp
                               return calculated compressed timestamps + last innerSectionsDurationsInMs = {0}
  */
  if (numberOfSection == 0) {
    return;
  }
  const auto sizeUnixTimestamps = unixTimestamps.size();
  const auto firstUnixTimestampInMs = unixTimestamps[0];
  compressedTimestampsContainerPb->set_first_unix_timestamp_ms(firstUnixTimestampInMs);

  if (numberOfSection == 1) {
    compressedTimestampsContainerPb->add_inner_sections_durations_ms(sizeUnixTimestamps == 1 ? 0 : unixTimestamps[1] - firstUnixTimestampInMs);
    compressedTimestampsContainerPb->add_outer_sections_durations_ms(0);
    compressedTimestampsContainerPb->add_sections_sizes(sizeUnixTimestamps);
    return;
  }

  compressedTimestampsContainerPb->add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb->add_inner_sections_durations_ms(unixTimestamps[1] - firstUnixTimestampInMs);
  compressedTimestampsContainerPb->add_sections_sizes(sectionIdxs[1]);

  for (size_t i = 1; i <= (sectionIdxs.size() - 2); i++) {
    const auto previousSectionIdx = sectionIdxs[i - 1];
    const auto currentSectionIdx = sectionIdxs[i];
    const auto nextSectionIdx = sectionIdxs[i + 1];
    compressedTimestampsContainerPb->add_inner_sections_durations_ms(unixTimestamps[currentSectionIdx + 1] - unixTimestamps[currentSectionIdx]);
    compressedTimestampsContainerPb->add_outer_sections_durations_ms(unixTimestamps[currentSectionIdx] - unixTimestamps[previousSectionIdx]);
    compressedTimestampsContainerPb->add_sections_sizes(nextSectionIdx - currentSectionIdx);
  }
  const auto lastSectionIdx = sectionIdxs.back();
  compressedTimestampsContainerPb->add_outer_sections_durations_ms(unixTimestamps[lastSectionIdx] - unixTimestamps[sectionIdxs[numberOfSection - 2]]);
  compressedTimestampsContainerPb->add_inner_sections_durations_ms(sizeUnixTimestamps - 1 == lastSectionIdx ? 0 : unixTimestamps[lastSectionIdx + 1] - unixTimestamps[lastSectionIdx]);
  compressedTimestampsContainerPb->add_sections_sizes(sizeUnixTimestamps - lastSectionIdx);
}

SectionIdxs TimestampsCompressor::findSectionIdxs(const UnixTimestamps& unixTimestampsInMs) noexcept {
  SectionIdxs sectionIdxs;
  if (unixTimestampsInMs.empty()) {
    return sectionIdxs;
  }
  Duration referenceTimeDurationInMs = 0;
  bool isNewSection = true;
  sectionIdxs.push_back(0);
  const auto numberOfElements = unixTimestampsInMs.size();
  for (size_t i = 1; i < numberOfElements; i++) {
    const auto timeDurationInMs = unixTimestampsInMs[i] - unixTimestampsInMs[i - 1];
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