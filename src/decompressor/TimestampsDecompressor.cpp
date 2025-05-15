//
// Created by Steve Merschel on 30.04.25.
//

#include <numeric>
#include "decompressor/TimestampsDecompressor.h"

using namespace PCore;

void TimestampsDecompressor::decompress(UnixTimestamps& unixTimestamps, const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) {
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
