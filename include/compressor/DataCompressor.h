//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_DATASERIALIZER_H
#define PCORE_CPP_DATASERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "DataForm.h"
#include "models/Data.h"

namespace PCore {
  class DataSerializer {
   public:
    /**
     * @brief Serialize to the dataPb pointer.
     *
     * This function serializes the given data into dataPb.
     *
     * @param dataPb The pointer to be serialised in.
     * @param data The data to be serialized.
     */
    static void serialize(DataPb* dataPb, const Data& data);

   private:
    static void validate(const Data& data);
  };
}
#endif  // PCORE_CPP_DATASERIALIZER_H
