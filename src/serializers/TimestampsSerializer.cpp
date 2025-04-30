//
// Created by Steve Merschel on 30.04.25.
//

#include "serializers/TimestampsSerializer.h"

using namespace PCore;

void TimestampsSerializer::serialize(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const UnixTimestamps& unixTimestamps) {

  const auto sectionIdxs = TimestampsSerializer::findSectionIdxs(unixTimestamps);
  const auto numberOfSection = sectionIdxs.size();

  /*
   * SectionIdxs.size = 0 -> no Timestamps are included
                               return default Values for not set section
   * SectionIdxs.size = 1 -> case 1 : just one section with one Timestamps
                               return firstUnixTimestampInMs, outerSectionsDurationsInMs = {0}, innerSectionsDurationsInMs = {0}
   *                         case 2 : one section with certain amount of Timestamps with same time Duration
                               return firstUnixTimestampInMs, outerSectionsDurationsInMs = {0}, innerSectionsDurationsInMs with one value
   (BestCase)
   * SectionIdxs.size > 1 -> case 1: normal condition (Last section hold at least 2 Timestamps)
                               return calculated compressed Timestamps
   *                         case 2: the last section hold just one timestamp
                               return calculated compressed Timestamps + last innerSectionsDurationsInMs = {0}
  */
  if (numberOfSection == 0) {
    return;
  }

  UnixTimestamp firstUnixTimestampInMs = unixTimestamps[0];
  compressedTimestampsContainerPb->set_first_unix_timestamp_ms(firstUnixTimestampInMs);

  if (numberOfSection == 1) {
    compressedTimestampsContainerPb->add_inner_sections_durations_ms(unixTimestamps.size() == 1 ? 0 : unixTimestamps[1] - firstUnixTimestampInMs);
    compressedTimestampsContainerPb->add_outer_sections_durations_ms(0);
    compressedTimestampsContainerPb->add_sections_sizes(unixTimestamps.size());
    return;
  }

  compressedTimestampsContainerPb->add_outer_sections_durations_ms(0);
  compressedTimestampsContainerPb->add_inner_sections_durations_ms(unixTimestamps[1] - firstUnixTimestampInMs);
  compressedTimestampsContainerPb->add_sections_sizes(sectionIdxs[1]);
  const auto numberOfDurations = sectionIdxs.size() - 1;
  for (size_t i = 1; i < numberOfDurations; i++) {
    const SectionIdx previousSectionIdx = sectionIdxs[i - 1];
    const SectionIdx currentSectionIdx = sectionIdxs[i];
    const SectionIdx nextSectionIdx = sectionIdxs[i + 1];
    compressedTimestampsContainerPb->add_inner_sections_durations_ms(unixTimestamps[currentSectionIdx + 1] - unixTimestamps[currentSectionIdx]);
    compressedTimestampsContainerPb->add_outer_sections_durations_ms(unixTimestamps[currentSectionIdx] - unixTimestamps[previousSectionIdx]);
    compressedTimestampsContainerPb->add_sections_sizes(nextSectionIdx - currentSectionIdx);
  }
  const auto lastSectionIdx = sectionIdxs.back();
  compressedTimestampsContainerPb->add_outer_sections_durations_ms(unixTimestamps[lastSectionIdx] - unixTimestamps[sectionIdxs[numberOfSection - 2]]);
  compressedTimestampsContainerPb->add_inner_sections_durations_ms(unixTimestamps.size() - 1 == lastSectionIdx ? 0 : unixTimestamps[lastSectionIdx + 1] - unixTimestamps[lastSectionIdx]);
  compressedTimestampsContainerPb->add_sections_sizes(unixTimestamps.size() - lastSectionIdx);
}

SectionIdxs TimestampsSerializer::findSectionIdxs(const UnixTimestamps& unixTimestampsInMs) noexcept {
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