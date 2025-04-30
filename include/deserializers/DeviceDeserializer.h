//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_DEVICEDESERIALIZER_H
#define PCORE_CPP_DEVICEDESERIALIZER_H

#include "ProtoBufDefinitions.h"
#include "models/Device.h"

using namespace PCore;

namespace PCore {
  class DeviceDeserializer {
   public:
    /**
     * @brief Deserialize to the device reference.
     *
     * This function deserializes the given devicePb into device.
     *
     * @param device The reference to be deserialized in.
     * @param devicePb The devicePb to be deserialized.
     */
    static void deserialize(Device& device, const DevicePb& devicePb);
  };
}
#endif  // PCORE_CPP_DEVICEDESERIALIZER_H
