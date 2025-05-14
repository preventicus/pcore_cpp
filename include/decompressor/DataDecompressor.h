//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_DATADECOMPRESSOR_H
#define PCORE_CPP_DATADECOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "DataForm.h"
#include "models/Data.h"

namespace PCore {
  class DataDecompressor {
   public:
    /**
     * @brief Decompress to the data reference.
     *
     * This function decompresses the given dataPb into data.
     *
     * @param data The reference to be decompressed in.
     * @param dataPb The dataPb to be decompressed.
     */
    static void decompress(Data& data, const DataPb& dataPb);

   private:
    static void validate(const DataPb& dataPb);
  };
}
#endif  // PCORE_CPP_DATADECOMPRESSOR_H
