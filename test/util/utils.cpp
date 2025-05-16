
#include "utils.h"

void fillIntValuesPb(SensorPb* sensor, const IntValues& values) {
  auto* intValuesContainer = sensor->mutable_int_values_container();
  for (auto val : values) {
    intValuesContainer->add_values(val);
  }
}

void fillDoubleValuesPb(SensorPb* sensor, const DoubleValues& values) {
  auto* doubleValuesContainer = sensor->mutable_double_values_container();
  for (auto val : values) {
    doubleValuesContainer->add_values(val);
  }
}

void fillCompressedTimestampsContainerPb(CompressedTimestampsContainerPb* timestamps, const UnixTimestamp fistUnixTimestamp, const std::vector<uint32_t>& innerSectionDurations, const std::vector<uint32_t>& outerSectionDurations, const std::vector<uint32_t>& sectionSizes) {
  timestamps->set_first_unix_timestamp_ms(fistUnixTimestamp);
  for (auto val : innerSectionDurations) {
    timestamps->add_inner_sections_durations_ms(val);
  }
  for (auto val : outerSectionDurations) {
    timestamps->add_outer_sections_durations_ms(val);
  }
  for (auto val : sectionSizes) {
    timestamps->add_sections_sizes(val);
  }
}
