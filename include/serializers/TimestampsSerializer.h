//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_TIMESTAMPSSERIALIZER_H
#define PCORE_CPP_TIMESTAMPSSERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "models/CompressedTimestamps.h"
#include "models/SectionIdxs.h"

namespace PCore {
  class TimestampsSerializer {
   public:
    /**
     * @brief Serialize to the compressedTimestampsContainerPb pointer.
     *
     * This function serializes the given unixTimestamps into compressedTimestampsContainerPb.
     *
     * @param compressedTimestampsContainerPb The pointer to be serialised in.
     * @param unixTimestamps The unixTimestamps to be serialized.
     */
    static void serialize(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const UnixTimestamps& unixTimestamps);

   private:
    /**
     * @brief Finds the section indexes in the given unixTimestampsInMs object.
     *
     * This function finds the section indexes in the given unixTimestampsInMs object and returns them as a SectionIdxs object.
     *
     * @param unixTimestampsInMs The unixTimestampsInMs object to find section indexes for.
     * @return A SectionIdxs object containing the section indexes.
     */
    [[nodiscard]] static SectionIdxs findSectionIdxs(const UnixTimestamps& unixTimestampsInMs) noexcept;

  };
}
#endif  // PCORE_CPP_TIMESTAMPSSERIALIZER_H
