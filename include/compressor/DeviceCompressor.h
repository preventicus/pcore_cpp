//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_DEVICECOMPRESSOR_H
#define PCORE_CPP_DEVICECOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "models/Device.h"

using namespace PCore;

namespace PCore {
  class DeviceCompressor {
   public:
    /**
     * @brief Compress to the devicePb pointer.
     *
     * This function compresses the given device into devicePb.
     *
     * @param devicePb The pointer to be compressed in.
     * @param device The device to be compressed.
     */
    static void compress(DevicePb* devicePb, const Device& device);
  };
}
#endif  // PCORE_CPP_DEVICECOMPRESSOR_H
