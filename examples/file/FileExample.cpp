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

// Writes the example data as binary pcore file and as decompressed JSON file and reads both again.
int main() {
  try {
    // writing binary: writePcoreBinary compresses the data itself, so the file carries the implemented version
    PcoreFile::writePcoreBinary(buildExampleData(), "dataWrite.pcore");

    // reading binary
    const auto dataReadPb = PcoreFile::readPcoreBinary("dataWrite.pcore");
    const auto jsonWritten = Converter::convertToJson(dataReadPb, DataForm::Decompressed, 2);
    std::cout << jsonWritten << std::endl;

    // writing JSON
    PcoreFile::writePcoreJson(jsonWritten, "dataWrite.pcore.json");

    // reading JSON
    const auto jsonRead = PcoreFile::readPcoreJson("dataWrite.pcore.json");
    const auto data = DataDecompressor::decompress(Converter::convertFromJson(jsonRead));
    std::cout << "Read " << data.timestamps.size() << " timestamps and " << data.sensors.size() << " sensors from dataWrite.pcore.json" << std::endl;
  } catch (const std::exception& exception) {
    std::cerr << "Error: " << exception.what() << std::endl;
    return 1;
  }
  return 0;
}
