/*

Created by Steve Merschel 2026

Copyright © 2026 PREVENTICUS GmbH

Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice,
   this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its contributors
   may be used to endorse or promote products derived from this software without
   specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*/

#include <exception>
#include <iostream>
#include "ExampleData.h"
#include "Pcore.h"

using namespace PCore;

namespace {
  std::string sensorTypeName(const SensorType& type) {
    if (holds<Photoplethysmograph>(type)) {
      return "photoplethysmograph";
    }
    if (holds<Accelerometer>(type)) {
      return "accelerometer";
    }
    if (holds<Electrocardiogram>(type)) {
      return "electrocardiogram";
    }
    return "none";
  }
}  // namespace

// Reads properties of compressed data without decompressing it.
int main() {
  try {
    const auto dataPb = DataCompressor::compress(buildExampleData());

    std::cout << "Number of Elements: " << Inspector::getNumberOfElements(dataPb) << std::endl;
    std::cout << "Number of Sections: " << Inspector::getNumberOfSections(dataPb) << std::endl;
    std::cout << "First Unix Timestamp: " << Inspector::getFirstUnixTimestamp(dataPb) << std::endl;
    std::cout << "Last Unix Timestamp: " << Inspector::getLastUnixTimestamp(dataPb) << std::endl;
    std::cout << "Containing sensors:";
    for (const auto& type : Inspector::getSensorTypes(dataPb)) {
      std::cout << " " << sensorTypeName(type);
    }
    std::cout << std::endl;
  } catch (const std::exception& exception) {
    std::cerr << "Error: " << exception.what() << std::endl;
    return 1;
  }
  return 0;
}
