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

#ifndef PCORE_CPP_DATADECOMPRESSOR_H
#define PCORE_CPP_DATADECOMPRESSOR_H

#include "ProtobufDefinitions.h"
#include "models/Data.h"

namespace PCore {
  /**
   * @class DataDecompressor
   * @brief Validates a DataPb and decompresses it into Data. This is the entry point of the decompression.
   */
  class DataDecompressor {
   public:
    /**
     * @brief Decompresses complete data: metadata, timestamps and sensors.
     *
     * The data is validated with Inspector::validateCompressed before it is decompressed. Sensors without sensor type
     * and sensors with the same identification are accepted (files written before pcore 2.1.0); their order is kept.
     *
     * @param dataPb The compressed data.
     * @return The decompressed data.
     * @throws InvalidDataException If the compressed data is structurally inconsistent.
     * @throws WrongValueException If a single value is outside of its allowed range (e.g. a timezone offset of 900).
     * @throws UnsupportedVersionException If the minimum reader version of the data (or its pcore version, if it has none) is
     *         newer than the version this library implements, or of another major version.
     */
    [[nodiscard]] static Data decompress(const DataPb& dataPb);

    /**
     * @brief Decompresses complete data into data, which is overwritten. See decompress(const DataPb&).
     * @param data The data to write into.
     * @param dataPb The compressed data.
     * @throws InvalidDataException If the compressed data is structurally inconsistent.
     * @throws WrongValueException If a single value is outside of its allowed range.
     * @throws UnsupportedVersionException If the minimum reader version of the data (or its pcore version, if it has none) is
     *         newer than the version this library implements, or of another major version.
     */
    static void decompress(Data& data, const DataPb& dataPb);
  };
}  // namespace PCore

#endif  // PCORE_CPP_DATADECOMPRESSOR_H
