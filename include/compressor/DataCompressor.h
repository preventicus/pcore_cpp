//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_DATACOMPRESSOR_H
#define PCORE_CPP_DATACOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "DataForm.h"
#include "models/Data.h"

namespace PCore {
  class DataCompressor {
   public:
    /**
     * @brief Compress to the dataPb pointer.
     *
     * This function compresses the given data into dataPb.
     *
     * @param dataPb The pointer to be compressed in.
     * @param data The data to be compressed.
     */
    static void compress(DataPb* dataPb, const Data& data);

   private:
    static void validate(const Data& data);
  };
}
#endif  // PCORE_CPP_DATACOMPRESSOR_H
