//
// Created by Steve Merschel on 26.05.25.
//

#include "PcoreEditor.h"
#include "models/SectionIdxs.h"

DataPbs PcoreEditor::split(const PCore::DataPb& dataPb, const UnixTimestamp& unixTimestamp) noexcept {
  const auto fistUnixTimestamp = dataPb.compressed_timestamps_container().first_unix_timestamp_ms();
  const auto innerSectionDuration = dataPb.compressed_timestamps_container().inner_sections_durations_ms();
  const auto outerSectionsDurations = dataPb.compressed_timestamps_container().outer_sections_durations_ms();
  const auto sectionsSizes = dataPb.compressed_timestamps_container().sections_sizes();

  const auto& metaData = dataPb.metadata();
  DataPb leftDataPb;
  leftDataPb.mutable_metadata()->CopyFrom(metaData);

  DataPb rightDataPb;
  rightDataPb.mutable_metadata()->CopyFrom(metaData);

  // 1. search section to split
  SectionIdx sectionIdx = 0;
  auto timestamp = fistUnixTimestamp;
  for (int i = 1; i< outerSectionsDurations.size(); i++) {
    timestamp += outerSectionsDurations[i];
    if (timestamp >= unixTimestamp) {
      timestamp -= outerSectionsDurations[i];
      sectionIdx = i - 1;
      break;
    }
  }

  // case 1 split is between two sections
  leftDataPb.mutable_compressed_timestamps_container()->set_first_unix_timestamp_ms(fistUnixTimestamp);

  for (int i = 0; i < sectionIdx; i++) {
    leftDataPb.mutable_compressed_timestamps_container()->add_inner_sections_durations_ms(innerSectionDuration[i]);
    leftDataPb.mutable_compressed_timestamps_container()->add_outer_sections_durations_ms(outerSectionsDurations[i]);
    leftDataPb.mutable_compressed_timestamps_container()->add_sections_sizes(sectionsSizes[i]);
  }




  rightDataPb.mutable_compressed_timestamps_container()->set_first_unix_timestamp_ms(timestamp);
  // case 2 split is within a section

  DataPbs datasPb;
  datasPb.push_back(leftDataPb);
  datasPb.push_back(rightDataPb);
  return datasPb;
}