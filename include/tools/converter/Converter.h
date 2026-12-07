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

#ifndef PCORE_CPP_CONVERTER_H
#define PCORE_CPP_CONVERTER_H

#include <cstddef>
#include <optional>
#include <string>
#include "ProtobufDefinitions.h"
#include "tools/converter/DataForm.h"

namespace PCore {
  /**
   * @struct ConvertFromJsonOptions
   * @brief Options of Converter::convertFromJson.
   */
  struct ConvertFromJsonOptions {
    /**
     * @brief The largest accepted size of the JSON string in bytes; a larger string is rejected before it is parsed.
     *        Unset (the default), there is no limit. See ReadPcoreBinaryOptions::maxSizeInBytes.
     */
    std::optional<size_t> maxSizeInBytes;
  };

  /**
   * @class Converter
   * @brief Converts compressed data (DataPb) into JSON and back.
   *
   * Two JSON forms exist, see DataForm:
   * - Compressed: the protobuf JSON format of the Data message. A sensor holds its values container and its sensor type
   *   directly, enum values are written by name (e.g. "COLOR_GREEN"), 64-bit integers as strings and fields with their
   *   default value are omitted. When reading, everything that the protobuf JSON format allows is accepted, in particular
   *   numbers for 64-bit integers, numbers for enum values and the field names of the proto file.
   * - Decompressed: the human-readable form of the pcore libraries, identical to the one of pcore_ts:
   *   {"metadata": {...}, "timestamps": [...], "sensors": [{"valuesType": "intValuesContainer", "values": [...],
   *   "electrocardiogram": {"channel": 1}}, ...]}; enum values are written by name without prefix (e.g. "GREEN", "X_COORDINATE").
   *
   * Unknown keys are ignored in both forms. Data read from JSON is validated like data read from a file.
   */
  class Converter {
   public:
    /**
     * @brief Converts compressed data into a JSON string.
     * @param dataPb The compressed data.
     * @param dataForm The form of the JSON.
     * @param indent Number of spaces for pretty-printing; 0 (default) writes minified JSON.
     * @return The JSON string.
     * @throws InvalidDataException If the data is structurally inconsistent.
     * @throws WrongValueException If a single value is outside of its allowed range.
     * @throws UnsupportedVersionException If the minimum reader version of the data (or its pcore version, if it has none) is
     *         newer than the version this library implements, or of another major version. Data of an older or a newer version
     *         that may be read is shown in both forms; JSON is a view for inspection, not an exchange format, and JSON of data
     *         of a newer version may lack fields that this library does not know.
     */
    [[nodiscard]] static std::string convertToJson(const DataPb& dataPb, DataForm dataForm, int indent = 0);

    /**
     * @brief Converts a JSON string of either form into compressed data. The form is recognized by the timestamps container
     *        (compressedTimestampsContainer or compressed_timestamps_container).
     * @param json The JSON string.
     * @param options Optional. {maxSizeInBytes} rejects a larger string before it is parsed.
     * @return The compressed data, validated.
     * @throws InvalidDataException If the string is larger than options.maxSizeInBytes, is not valid JSON, does not have the
     *                              structure of one of the two forms or holds structurally inconsistent data.
     * @throws WrongValueException If a single value is outside of its allowed range. This includes a number that does not fit
     *                             into a 64-bit floating-point number (e.g. 1e999), wherever it stands in the JSON (C++-specific).
     * @throws UnsupportedVersionException If the version of the data is newer than the version this library implements, or of
     *         another major version: for the compressed form its minimum reader version (or its pcore version, if it has none),
     *         for the decompressed form, which is compressed, its pcore version.
     */
    [[nodiscard]] static DataPb convertFromJson(const std::string& json, const ConvertFromJsonOptions& options = {});
  };
}  // namespace PCore

#endif  // PCORE_CPP_CONVERTER_H
