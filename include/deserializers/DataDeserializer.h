//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_DATADESERIALIZER_H
#define PCORE_CPP_DATADESERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "DataForm.h"
#include "models/Data.h"

namespace PCore {
  class DataDeserializer {
   public:
    /**
     * @brief Deserialize to the data reference.
     *
     * This function deserializes the given dataPb into data.
     *
     * @param data The reference to be deserialized in.
     * @param dataPb The dataPb to be deserialized.
     */
    static void deserialize(Data& data, const DataPb& dataPb);

   private:
    static void validate(const DataPb& dataPb);
  };
}
#endif  // PCORE_CPP_DATADESERIALIZER_H
