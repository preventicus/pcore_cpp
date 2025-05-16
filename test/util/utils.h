
#ifndef PCORE_TEST_UTIL_H
#define PCORE_TEST_UTIL_H

#include "ProtoBufDefinitions.h"
#include "models/Values.h"
#include "models/UnixTimestamp.h"

void fillIntValuesPb(SensorPb* sensor, const IntValues& values);
void fillDoubleValuesPb(SensorPb* sensor, const DoubleValues& values);
void fillCompressedTimestampsContainerPb(CompressedTimestampsContainerPb* timestamps, UnixTimestamp fistUnixTimestamp, const std::vector<uint32_t>& innerSectionDurations, const std::vector<uint32_t>& outerSectionDurations, const std::vector<uint32_t>& sectionSizes);

#endif  // PCORE_TEST_UTIL_H
