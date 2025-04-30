//
// Created by Steve Merschel on 30.04.25.
//

#ifndef PCORE_CPP_DEVICE_H
#define PCORE_CPP_DEVICE_H

#include "string"
#include "Version.h"

using namespace PCore;

// todo doxygen

namespace PCore {
  struct Device {
    std::string name;
    std::string manufacturer;
    std::string id;
    Version firmwareVersion = {};
  };
}

#endif  // PCORE_CPP_DEVICE_H
