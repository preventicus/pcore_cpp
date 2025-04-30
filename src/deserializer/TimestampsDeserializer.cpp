//
// Created by Steve Merschel on 30.04.25.
//

#include <numeric>
#include "deserializers/TimestampsDeserializer.h"

using namespace PCore;

void TimestampsDeserializer::deserialize(UnixTimestamps& unixTimestamps, const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) {
  auto firstUnixTimestampInMs = compressedTimestampsContainerPb.first_unix_timestamp_ms();
  const auto& outerSectionsDurationsInMs = compressedTimestampsContainerPb.outer_sections_durations_ms();
  const auto& innerSectionsDurationsInMs = compressedTimestampsContainerPb.inner_sections_durations_ms();
  const auto& sectionsSizes = compressedTimestampsContainerPb.sections_sizes();
  const auto numberOfUnixTimestamps = std::accumulate(sectionsSizes.begin(), sectionsSizes.end(), static_cast<size_t>(0));
  unixTimestamps.reserve(numberOfUnixTimestamps);
  const auto numberOfSections = sectionsSizes.size();
  for (int i = 0; i < numberOfSections; i++) {  // int i, since protobuf works internally with int
    firstUnixTimestampInMs += outerSectionsDurationsInMs[i];
    const auto numberOfCompressedValues = sectionsSizes[i];
    for (size_t j = 0; j < numberOfCompressedValues; j++) {
      unixTimestamps.emplace_back(firstUnixTimestampInMs + j * innerSectionsDurationsInMs[i]);
    }
  }
}
