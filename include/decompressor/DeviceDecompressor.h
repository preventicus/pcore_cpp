//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_DEVICEDECOMPRESSOR_H
#define PCORE_CPP_DEVICEDECOMPRESSOR_H

#include "ProtoBufDefinitions.h"
#include "models/Device.h"

using namespace PCore;

namespace PCore {
  class DeviceDecompressor {
   public:
    /**
     * @brief Decompress to the device reference.
     *
     * This function decompresses the given devicePb into device.
     *
     * @param device The reference to be decompressed in.
     * @param devicePb The devicePb to be decompressed.
     */
    static void decompress(Device& device, const DevicePb& devicePb);
  };
}
#endif  // PCORE_CPP_DEVICEDECOMPRESSOR_H
