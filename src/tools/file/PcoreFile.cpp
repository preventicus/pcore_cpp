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

#include "tools/file/PcoreFile.h"
#include <cerrno>
#include <fstream>
#include <iterator>
#include <system_error>
#include "Exceptions.h"
#include "tools/inspector/Inspector.h"

using namespace PCore;

namespace {
  [[noreturn]] void throwFileError(const std::string& functionName, const std::string& path) {
    const int error = errno != 0 ? errno : EIO;
    throw std::system_error(error, std::generic_category(), functionName + ": " + path);
  }

  std::string readFile(const std::string& functionName, const std::string& path) {
    errno = 0;
    std::ifstream stream(path, std::ios::binary);
    if (!stream) {
      throwFileError(functionName, path);
    }
    std::string content((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());
    if (stream.bad()) {
      throwFileError(functionName, path);
    }
    return content;
  }

  void writeFile(const std::string& functionName, const std::string& content, const std::string& path) {
    errno = 0;
    std::ofstream stream(path, std::ios::binary | std::ios::trunc);
    if (!stream) {
      throwFileError(functionName, path);
    }
    stream.write(content.data(), static_cast<std::streamsize>(content.size()));
    stream.close();
    if (!stream) {
      throwFileError(functionName, path);
    }
  }
}  // namespace

void PcoreFile::writePcoreBinary(const DataPb& dataPb, const std::string& path) {
  Inspector::validateCompressed(dataPb);
  std::string raw;
  if (!dataPb.SerializeToString(&raw)) {
    // unreachable: a proto3 message without required fields can always be serialized
    throw InvalidDataException("PcoreFile::writePcoreBinary", "The data cannot be serialized");
  }
  writeFile("PcoreFile::writePcoreBinary", raw, path);
}

DataPb PcoreFile::readPcoreBinary(const std::string& path, const ReadPcoreBinaryOptions& options) {
  const auto raw = readFile("PcoreFile::readPcoreBinary", path);
  DataPb dataPb;
  if (!dataPb.ParseFromString(raw)) {
    // the file is truncated, damaged or not a pcore file
    throw InvalidDataException("PcoreFile::readPcoreBinary", "The file cannot be decoded as pcore data: " + path);
  }
  if (options.validate) {
    Inspector::validateCompressed(dataPb);
  }
  return dataPb;
}

void PcoreFile::writePcoreJson(const std::string& json, const std::string& path) {
  writeFile("PcoreFile::writePcoreJson", json, path);
}

std::string PcoreFile::readPcoreJson(const std::string& path) {
  return readFile("PcoreFile::readPcoreJson", path);
}
