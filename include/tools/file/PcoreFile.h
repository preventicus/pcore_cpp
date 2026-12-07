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

#ifndef PCORE_CPP_PCOREFILE_H
#define PCORE_CPP_PCOREFILE_H

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include "ProtobufDefinitions.h"
#include "models/Data.h"

namespace PCore {
  /**
   * @struct ReadPcoreBinaryOptions
   * @brief Options of PcoreFile::readPcoreBinary and PcoreFile::decodePcoreBinary.
   */
  struct ReadPcoreBinaryOptions {
    /**
     * @brief Whether the decoded data is validated with Inspector::validateCompressed. Defaults to true.
     *
     * Set it to false only to examine a file that the validation rejects, e.g. to find out what is wrong with it.
     * The returned data is then not checked: the get... functions of the Inspector may return meaningless results for it
     * (but they are safe to call),
     * and decompressing or converting it still fails.
     */
    bool validate = true;

    /**
     * @brief The largest accepted size of the file or bytes in bytes; larger input is rejected before it is read or decoded.
     *
     * Unset (the default), only the limit of protobuf applies (2 GiB). Set it when the data comes from a source you do not
     * control: decoding and decompressing can need about 35 times the size of the data in memory, e.g. 1.7 GiB for a valid
     * file of 48 MiB with one byte per value. Usual recordings are far smaller (about 500 KB), so e.g. 50 MB leaves room.
     */
    std::optional<size_t> maxSizeInBytes;
  };

  /**
   * @struct ReadPcoreJsonOptions
   * @brief Options of PcoreFile::readPcoreJson.
   */
  struct ReadPcoreJsonOptions {
    /**
     * @brief The largest accepted size of the file in bytes; a larger file is rejected before it is read. Unset (the default),
     *        there is no limit. See ReadPcoreBinaryOptions::maxSizeInBytes.
     */
    std::optional<size_t> maxSizeInBytes;
  };

  /**
   * @class PcoreFile
   * @brief Reads and writes pcore data as binary *.pcore files and as JSON files.
   *
   * Writing replaces a file as a whole: the content is written into a new file next to it ("<path>.tmp-<number>"), which
   * then takes the place of the old file. If writing fails, e.g. because the disk is full, the old file is left as it was.
   * The directory must therefore be writable, an existing file keeps its permissions, and a symbolic link is followed.
   * A new file can only be read and written by its owner (0600), since it holds health data; to share it with other users,
   * change its permissions after writing, they are kept when it is written again.
   */
  class PcoreFile {
   public:
    /**
     * @brief Compresses data and writes it as a binary pcore file.
     *
     * Only data that this library has compressed itself is written (rule for writing of the pcore specification), so every file
     * carries the implemented version (PcoreVersion, PcoreMinReaderVersion) and satisfies all rules for compressing.
     *
     * @param data The decompressed data.
     * @param path The path of the file.
     * @throws InvalidDataException If the data is structurally inconsistent, e.g. empty, or larger than 2 GiB, the largest data
     *                              protobuf can serialize.
     * @throws WrongValueException If a single value is outside of its allowed range.
     * @throws UnsupportedVersionException If the pcore version of the data is newer than the version this library implements, or
     *         of another major version.
     * @throws std::system_error If the file cannot be written.
     */
    static void writePcoreBinary(const Data& data, const std::string& path);

    /**
     * @brief Writes compressed data as a binary pcore file, after decompressing and compressing it again.
     *
     * A compressed object does not tell whether this library has compressed it, but only data that it has compressed itself is
     * written (rule for writing of the pcore specification). So the data is decompressed and compressed again, with all rules for
     * reading and compressing: data of an older version is written as data of the implemented version, data of a newer version
     * is rejected, also if it may be read, and data that violates a rule for compressing, e.g. a file written before the channel
     * fields existed with two sensors of the same identification, is rejected. Prefer writePcoreBinary(const Data&, ...) for data
     * that is at hand decompressed: decompressing again costs time and memory.
     *
     * @param dataPb The compressed data.
     * @param path The path of the file.
     * @throws InvalidDataException If the data is structurally inconsistent, e.g. empty, or larger than 2 GiB, the largest data
     *                              protobuf can serialize.
     * @throws WrongValueException If a single value is outside of its allowed range.
     * @throws UnsupportedVersionException If the minimum reader version of the data (or its pcore version, if it has none) is
     *         not supported, or its pcore version is newer than the version this library implements, or of another major version.
     * @throws std::system_error If the file cannot be written.
     */
    static void writePcoreBinary(const DataPb& dataPb, const std::string& path);

    /**
     * @brief Compresses data and returns the content of a binary pcore file, like writePcoreBinary, but as bytes instead of a file.
     *
     * Use it for content that is not written to the local disk by this class, e.g. sent over the network or stored in a
     * database; it is the counterpart of decodePcoreBinary. The bytes are the same that writePcoreBinary writes into the file.
     *
     * @param data The decompressed data.
     * @return The content of the binary pcore file.
     * @throws InvalidDataException If the data is structurally inconsistent, e.g. empty, or larger than 2 GiB, the largest data
     *                              protobuf can serialize.
     * @throws WrongValueException If a single value is outside of its allowed range.
     * @throws UnsupportedVersionException If the pcore version of the data is newer than the version this library implements, or
     *         of another major version.
     */
    [[nodiscard]] static std::string encodePcoreBinary(const Data& data);

    /**
     * @brief Returns the content of a binary pcore file for compressed data, after decompressing and compressing it again, like
     *        writePcoreBinary, but as bytes instead of a file.
     *
     * Always use it, and never DataPb::SerializeAsString or SerializeToString alone, to give out compressed data in any way:
     * only data that this library has compressed itself may be written (rule for writing of the pcore specification), and a
     * compressed object does not tell whether that is the case. So the data is decompressed and compressed again, with the same
     * rules as in writePcoreBinary(const DataPb&, ...): data of an older version gets the implemented version, data of a newer
     * version is rejected. To pass on the bytes of a file unchanged, pass on the bytes that were read.
     *
     * @param dataPb The compressed data.
     * @return The content of the binary pcore file.
     * @throws InvalidDataException If the data is structurally inconsistent, e.g. empty, or larger than 2 GiB, the largest data
     *                              protobuf can serialize.
     * @throws WrongValueException If a single value is outside of its allowed range.
     * @throws UnsupportedVersionException If the minimum reader version of the data (or its pcore version, if it has none) is
     *         not supported, or its pcore version is newer than the version this library implements, or of another major version.
     */
    [[nodiscard]] static std::string encodePcoreBinary(const DataPb& dataPb);

    /**
     * @brief Reads a binary pcore file and validates its content.
     *
     * Data from a file is therefore valid compressed data, as the Inspector and the Converter expect it.
     *
     * @param path The path of the file.
     * @param options Optional. {false} returns the decoded data without validating it, which is meant for examining a file
     *                that the validation rejects.
     * @return The compressed data, validated unless the validation was switched off.
     * @throws InvalidDataException If the file is larger than options.maxSizeInBytes or than 2 GiB (the largest data protobuf can
     *                              parse; it is not read then),
     *                              if the content cannot be decoded (e.g. a truncated file or a file of another format),
     *                              or if the data is structurally inconsistent, e.g. empty.
     * @throws WrongValueException If a single value is outside of its allowed range.
     * @throws UnsupportedVersionException If the minimum reader version of the data (or its pcore version, if it has none) is
     *         newer than the version this library implements, or of another major version.
     * @throws std::system_error If the file cannot be read, e.g. because it does not exist.
     */
    [[nodiscard]] static DataPb readPcoreBinary(const std::string& path, const ReadPcoreBinaryOptions& options = {});

    /**
     * @brief Decodes the content of a binary pcore file and validates it, like readPcoreBinary, but from bytes instead of a path.
     *
     * Use it for content that is not read from the local disk by this class, e.g. received over the network or read from a
     * database; it is the counterpart of encodePcoreBinary. Do not decode such content with DataPb::ParseFromString alone: that
     * does not validate it.
     *
     * @param bytes The content of a binary pcore file, e.g. a std::string; a std::vector<uint8_t> can be passed as
     *              {reinterpret_cast<const char*>(bytes.data()), bytes.size()}.
     * @param options Optional. {false} returns the decoded data without validating it, which is meant for examining data that
     *                the validation rejects.
     * @return The compressed data, validated unless the validation was switched off.
     * @throws InvalidDataException If the bytes are more than options.maxSizeInBytes or 2 GiB or more (the largest data protobuf can
     *                              parse), if they cannot be
     *                              decoded (e.g. truncated content or content of another format), or if the data is structurally
     *                              inconsistent, e.g. empty.
     * @throws WrongValueException If a single value is outside of its allowed range.
     * @throws UnsupportedVersionException If the minimum reader version of the data (or its pcore version, if it has none) is
     *         newer than the version this library implements, or of another major version.
     */
    [[nodiscard]] static DataPb decodePcoreBinary(std::string_view bytes, const ReadPcoreBinaryOptions& options = {});

    /**
     * @brief Writes a JSON string into a file (UTF-8).
     * @param json The JSON string, e.g. from Converter::convertToJson.
     * @param path The path of the file.
     * @throws std::system_error If the file cannot be written.
     */
    static void writePcoreJson(const std::string& json, const std::string& path);

    /**
     * @brief Reads the content of a JSON file.
     * @param path The path of the file.
     * @param options Optional. {maxSizeInBytes} rejects a larger file before it is read.
     * @return The content of the file, e.g. for Converter::convertFromJson.
     * @throws InvalidDataException If the file is larger than options.maxSizeInBytes.
     * @throws std::system_error If the file cannot be read.
     */
    [[nodiscard]] static std::string readPcoreJson(const std::string& path, const ReadPcoreJsonOptions& options = {});
  };
}  // namespace PCore

#endif  // PCORE_CPP_PCOREFILE_H
