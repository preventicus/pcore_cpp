//
// Created by Steve Merschel on 26.05.25.
//

#ifndef PCORE_CPP_PCOREEDITOR_H
#define PCORE_CPP_PCOREEDITOR_H

#include "vector"
#include "ProtoBufDefinitions.h"
#include "models/UnixTimestamp.h"

using DataPbs = std::vector<PCore::DataPb>;

class PcoreEditor {
 public:
  [[nodiscard]] static DataPbs split(const PCore::DataPb& dataPb, const UnixTimestamp& unixTimestamp) noexcept;
};

#endif  // PCORE_CPP_PCOREEDITOR_H
