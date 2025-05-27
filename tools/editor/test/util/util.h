//
// Created by Steve Merschel on 27.05.25.
//

#ifndef PCORE_CPP_UTIL_H
#define PCORE_CPP_UTIL_H

#include "ProtoBufDefinitions.h"
#include "models/Data.h"
#include "compressor/DataCompressor.h"

bool operator==(const PCore::DataPb& left, const PCore::DataPb& right);

template<typename T>
void build(DataPb* dataPb, const UnixTimestamps& unixTimestamps, const T& values);

#endif  // PCORE_CPP_UTIL_H
