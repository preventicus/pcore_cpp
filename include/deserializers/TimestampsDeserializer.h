//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_TIMESTAMPSDESERIALIZER_H
#define PCORE_CPP_TIMESTAMPSDESERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "models/CompressedTimestamps.h"

namespace PCore {
  class TimestampsDeserializer {
   public:
    /**
     * @brief Deserialize to the unixTimestamps reference.
     *
     * This function deserializes the given unixTimestampsPb into unixTimestamps.
     *
     * @param unixTimestamps The reference to be deserialized in.
     * @param compressedTimestampsContainerPb The compressedTimestampsContainerPb to be deserialized.
     */
    static void deserialize(UnixTimestamps& unixTimestamps, const CompressedTimestampsContainerPb& compressedTimestampsContainerPb);
  };
}
#endif  // PCORE_CPP_TIMESTAMPSDESERIALIZER_H
