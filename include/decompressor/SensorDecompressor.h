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

#ifndef PCORE_CPP_SENSORDECOMPRESSOR_H
#define PCORE_CPP_SENSORDECOMPRESSOR_H

#include "ProtobufDefinitions.h"
#include "models/Sensor.h"

namespace PCore {
  /**
   * @class SensorDecompressor
   * @brief Decompresses a Sensor (its sensor type and its values) from its protobuf message.
   */
  class SensorDecompressor {
   public:
    /**
     * @brief Reads a sensor from sensorPb: its sensor type (if set) and its decompressed values.
     * @param sensor The sensor to write into.
     * @param sensorPb The protobuf message.
     */
    static void decompress(Sensor& sensor, const SensorPb& sensorPb);

    /**
     * @brief Returns the sensor type of sensorPb, std::nullopt if it has none (files written before pcore 2.1.0).
     * @param sensorPb The protobuf message.
     * @return The sensor type.
     */
    [[nodiscard]] static SensorType decompressType(const SensorPb& sensorPb) noexcept;

    /**
     * @brief Implements the algorithm DecompressIntegerValues of the pcore specification: the cumulative sum of the differences, starting from zero.
     *
     * The sums must fit into int64, which Inspector::validateCompressed checks (rule 8); otherwise they wrap around.
     *
     * @param compressedValues The differences.
     * @return The integer values.
     */
    [[nodiscard]] static IntValues decompressIntValues(const IntValues& compressedValues) noexcept;

    /**
     * @brief Implements the algorithm DecompressDoubleValues of the pcore specification: the values are returned unchanged.
     * @param compressedValues The stored double values.
     * @return A copy of the values.
     */
    [[nodiscard]] static DoubleValues decompressDoubleValues(const DoubleValues& compressedValues);
  };
}  // namespace PCore

#endif  // PCORE_CPP_SENSORDECOMPRESSOR_H
