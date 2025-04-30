//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_DEVICESERIALIZER_H
#define PCORE_CPP_DEVICESERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "models/Device.h"

using namespace PCore;

namespace PCore {
  class DeviceSerializer {
   public:
    /**
     * @brief Serialize to the devicePb pointer.
     *
     * This function serializes the given device into devicePb.
     *
     * @param devicePb The pointer to be serialised in.
     * @param device The device to be serialized.
     */
    static void serialize(DevicePb* devicePb, const Device& device);
  };
}
#endif  // PCORE_CPP_DEVICESERIALIZER_H
