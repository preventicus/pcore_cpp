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
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cerrno>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <random>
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

  [[noreturn]] void throwFileError(const std::string& functionName, const std::string& path, const int error) {
    throw std::system_error(error, std::generic_category(), functionName + ": " + path);
  }

  // Creates a new file with a random name next to targetPath, opened for writing. Returns its descriptor and sets temporaryPath.
  int createTemporaryFile(const std::filesystem::path& targetPath, std::string& temporaryPath) {
    std::random_device randomDevice;
    for (int attempt = 0; attempt < 100; attempt++) {
      temporaryPath = targetPath.string() + ".tmp-" + std::to_string(randomDevice());
      // O_EXCL: never open an existing file, so that nothing else is overwritten; the mode is restricted by the umask as usual
      const int descriptor = ::open(temporaryPath.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0666);
      if (descriptor >= 0 || errno != EEXIST) {
        return descriptor;
      }
    }
    errno = EEXIST;
    return -1;
  }

  bool writeAll(const int descriptor, const std::string& content) {
    const char* data = content.data();
    size_t remaining = content.size();
    while (remaining > 0) {
      const ssize_t written = ::write(descriptor, data, remaining);
      if (written < 0) {
        if (errno == EINTR) {
          continue;
        }
        return false;
      }
      data += written;
      remaining -= static_cast<size_t>(written);
    }
    return true;
  }

  /*
   * Replaces the file at path with content, or creates it.
   *
   * The content is written into a new file next to it, which then replaces the old file by renaming. Renaming within a
   * directory is atomic, so the file at path is always either the complete old or the complete new one: a full disk or a
   * terminated process leaves the old file intact (at most a stale temporary file "<path>.tmp-<number>" remains when the
   * process is terminated). If path is a symbolic link, the file it points to is replaced, as when writing into it.
   * An existing file keeps its permissions; a new one gets the usual ones (0666 restricted by the umask).
   */
  void writeFile(const std::string& functionName, const std::string& content, const std::string& path) {
    std::error_code errorCode;
    const auto targetPath = std::filesystem::weakly_canonical(path, errorCode);  // resolves symbolic links
    if (errorCode) {
      throwFileError(functionName, path, errorCode.value());
    }

    std::string temporaryPath;
    const int descriptor = createTemporaryFile(targetPath, temporaryPath);
    if (descriptor < 0) {
      throwFileError(functionName, path, errno);
    }
    const auto fail = [&](const int error) {
      ::close(descriptor);
      ::unlink(temporaryPath.c_str());
      throwFileError(functionName, path, error);
    };

    struct stat targetStatus {};
    if (::stat(targetPath.c_str(), &targetStatus) == 0 && ::fchmod(descriptor, targetStatus.st_mode & 07777) != 0) {
      fail(errno);
    }
    if (!writeAll(descriptor, content) || ::fsync(descriptor) != 0) {
      fail(errno);
    }
    if (::close(descriptor) != 0) {
      const int error = errno;
      ::unlink(temporaryPath.c_str());
      throwFileError(functionName, path, error);
    }
    if (::rename(temporaryPath.c_str(), targetPath.c_str()) != 0) {
      const int error = errno;
      ::unlink(temporaryPath.c_str());
      throwFileError(functionName, path, error);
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
