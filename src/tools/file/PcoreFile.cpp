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
#include <limits>
#include <optional>
#include <random>
#include <system_error>
#include <utility>
#include "Exceptions.h"
#include "compressor/DataCompressor.h"
#include "decompressor/DataDecompressor.h"
#include "tools/inspector/Inspector.h"

using namespace PCore;

namespace {
  // C++-specific: protobuf can only serialize and parse messages smaller than 2 GiB (pcore_ts runs out of memory long before).
  constexpr size_t MAX_PROTOBUF_MESSAGE_SIZE = std::numeric_limits<int32_t>::max();
  const std::string TOO_LARGE_MESSAGE = "is larger than 2 GiB, the largest data protobuf can serialize and parse";

  // the message for input larger than the maximum of the options; the maximum is a setting, not a value of the data
  std::string largerThanMaximumMessage(const std::string& subject, const size_t maxSizeInBytes) {
    return subject + " is larger than the maximum of " + std::to_string(maxSizeInBytes) + " bytes given in the options";
  }

  // the effective limit of binary data and the message for data beyond it: the maximum of the options or the limit of protobuf
  std::pair<size_t, std::string> binarySizeLimit(const std::string& subject, const std::optional<size_t> maxSizeInBytes) {
    if (maxSizeInBytes.has_value() && *maxSizeInBytes < MAX_PROTOBUF_MESSAGE_SIZE) {
      return {*maxSizeInBytes, largerThanMaximumMessage(subject, *maxSizeInBytes)};
    }
    return {MAX_PROTOBUF_MESSAGE_SIZE, subject + " " + TOO_LARGE_MESSAGE};
  }

  [[noreturn]] void throwFileError(const std::string& functionName, const std::string& path, const int error) {
    throw std::system_error(error, std::generic_category(), functionName + ": " + path);
  }

  /*
   * Reads the whole content of a file. Every error of the file system is thrown as std::system_error with the error number
   * of the failing call: a directory (EISDIR, as in pcore_ts), a missing file, but also a read error in the middle of the
   * file, which must not look like the end of the file. A file larger than maxSize is rejected with an InvalidDataException
   * with tooLargeMessage, if possible before it is read.
   */
  std::string readFile(const std::string& functionName, const std::string& path, const std::optional<size_t> maxSize, const std::string& tooLargeMessage) {
    const int descriptor = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
    if (descriptor < 0) {
      throwFileError(functionName, path, errno);
    }
    const auto fail = [&](const int error) {
      ::close(descriptor);
      throwFileError(functionName, path, error);
    };

    struct stat status {};
    if (::fstat(descriptor, &status) != 0) {
      fail(errno);
    }
    if (S_ISDIR(status.st_mode)) {
      fail(EISDIR);
    }
    const auto tooLarge = [&] {
      ::close(descriptor);
      throw InvalidDataException(functionName, tooLargeMessage + ": " + path);
    };
    std::string content;
    if (S_ISREG(status.st_mode)) {
      if (maxSize.has_value() && static_cast<uint64_t>(status.st_size) > *maxSize) {
        tooLarge();
      }
      content.reserve(static_cast<size_t>(status.st_size));
    }
    // read until the end, also beyond the size above, which may change or be 0 (e.g. for a pipe)
    char buffer[64 * 1024];
    while (true) {
      const ssize_t numberOfBytes = ::read(descriptor, buffer, sizeof(buffer));
      if (numberOfBytes == 0) {
        break;
      }
      if (numberOfBytes < 0) {
        if (errno == EINTR) {
          continue;
        }
        fail(errno);
      }
      content.append(buffer, static_cast<size_t>(numberOfBytes));
      // the size above may have been 0 (e.g. for a pipe) or the file may have grown since
      if (maxSize.has_value() && content.size() > *maxSize) {
        tooLarge();
      }
    }
    ::close(descriptor);
    return content;
  }

  // Creates a new file with a random name next to targetPath, opened for writing. Returns its descriptor and sets temporaryPath.
  int createTemporaryFile(const std::filesystem::path& targetPath, std::string& temporaryPath) {
    std::random_device randomDevice;
    for (int attempt = 0; attempt < 100; attempt++) {
      temporaryPath = targetPath.string() + ".tmp-" + std::to_string(randomDevice());
      // O_EXCL: never open an existing file, so that nothing else is overwritten. Mode 0600: only the owner may read and
      // write the file, since it holds health data (further restricted by the umask as usual).
      const int descriptor = ::open(temporaryPath.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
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
   * An existing file keeps its permissions; a new one can only be read and written by its owner (0600).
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

  /*
   * Decodes the content of a binary pcore file and, unless switched off, validates it. The size must have been checked to be
   * smaller than 2 GiB. decodingErrorMessage is the message for content that cannot be decoded, which is truncated, damaged
   * or not pcore data.
   */
  DataPb decodeAndValidate(const std::string_view bytes, const ReadPcoreBinaryOptions& options, const char* functionName, const std::string& decodingErrorMessage) {
    DataPb dataPb;
    if (!dataPb.ParseFromArray(bytes.data(), static_cast<int>(bytes.size()))) {
      throw InvalidDataException(functionName, decodingErrorMessage);
    }
    if (options.validate) {
      Inspector::validateCompressed(dataPb);
    }
    return dataPb;
  }

  /*
   * Compresses data and returns the content of a binary pcore file for it, the part of writing shared by encodePcoreBinary and
   * writePcoreBinary. Rule for writing of the pcore specification: only data that this library has compressed itself is given
   * out. functionName is the name of the public function, for the message of data that is too large.
   */
  std::string encode(const Data& data, const char* functionName) {
    const auto dataPb = DataCompressor::compress(data);  // validation is done in the compress method
    // C++-specific, checked here and not by the Inspector, since only the binary form has this limit (JSON, for example, has not)
    if (dataPb.ByteSizeLong() > MAX_PROTOBUF_MESSAGE_SIZE) {
      throw InvalidDataException(functionName, "The data " + TOO_LARGE_MESSAGE);
    }
    std::string raw;
    if (!dataPb.SerializeToString(&raw)) {
      // unreachable: a proto3 message without required fields and smaller than 2 GiB can always be serialized
      throw InvalidDataException(functionName, "The data cannot be serialized");
    }
    return raw;
  }
}  // namespace

std::string PcoreFile::encodePcoreBinary(const Data& data) {
  return encode(data, "PcoreFile::encodePcoreBinary");
}

std::string PcoreFile::encodePcoreBinary(const DataPb& dataPb) {
  // A compressed object does not tell whether this library has compressed it (rule for writing of the pcore specification),
  // so it is decompressed and compressed again, with all rules for reading and compressing
  return encodePcoreBinary(DataDecompressor::decompress(dataPb));
}

void PcoreFile::writePcoreBinary(const Data& data, const std::string& path) {
  // the same content as encodePcoreBinary; the message of data that is too large names this function
  writeFile("PcoreFile::writePcoreBinary", encode(data, "PcoreFile::writePcoreBinary"), path);
}

void PcoreFile::writePcoreBinary(const DataPb& dataPb, const std::string& path) {
  // decompressed and compressed again, as in encodePcoreBinary
  writePcoreBinary(DataDecompressor::decompress(dataPb), path);
}

DataPb PcoreFile::readPcoreBinary(const std::string& path, const ReadPcoreBinaryOptions& options) {
  const auto [maxSize, tooLargeMessage] = binarySizeLimit("The file", options.maxSizeInBytes);
  const auto raw = readFile("PcoreFile::readPcoreBinary", path, maxSize, tooLargeMessage);
  return decodeAndValidate(raw, options, "PcoreFile::readPcoreBinary", "The file cannot be decoded as pcore data: " + path);
}

DataPb PcoreFile::decodePcoreBinary(const std::string_view bytes, const ReadPcoreBinaryOptions& options) {
  const auto [maxSize, tooLargeMessage] = binarySizeLimit("The data", options.maxSizeInBytes);
  if (bytes.size() > maxSize) {
    throw InvalidDataException("PcoreFile::decodePcoreBinary", tooLargeMessage);
  }
  return decodeAndValidate(bytes, options, "PcoreFile::decodePcoreBinary", "The data cannot be decoded as pcore data");
}

void PcoreFile::writePcoreJson(const std::string& json, const std::string& path) {
  writeFile("PcoreFile::writePcoreJson", json, path);
}

std::string PcoreFile::readPcoreJson(const std::string& path, const ReadPcoreJsonOptions& options) {
  const auto tooLargeMessage = options.maxSizeInBytes.has_value() ? largerThanMaximumMessage("The file", *options.maxSizeInBytes) : std::string();
  return readFile("PcoreFile::readPcoreJson", path, options.maxSizeInBytes, tooLargeMessage);
}
