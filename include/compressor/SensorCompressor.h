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

#ifndef PCORE_CPP_SENSORCOMPRESSOR_H
#define PCORE_CPP_SENSORCOMPRESSOR_H

#include "ProtobufDefinitions.h"
#include "models/Sensor.h"

namespace PCore {
  /**
   * @class SensorCompressor
   * @brief Compresses a Sensor (its sensor type and its values) into its protobuf message.
   */
  class SensorCompressor {
   public:
    /**
     * @brief Writes a sensor into sensorPb: its sensor type and its compressed values.
     *
     * Integer values are delta encoded (CompressIntegerValues), double values are stored unchanged.
     *
     * @param sensorPb The protobuf message to write into; it is cleared first.
     * @param sensor The sensor.
     */
    static void compress(SensorPb* sensorPb, const Sensor& sensor);

    /**
     * @brief Implements the algorithm CompressIntegerValues of the pcore specification.
     *
     * The first value is stored as difference to zero, every other value as difference to its predecessor.
     * The differences must fit into int64, which Inspector::validateDecompressed checks (rule 6); otherwise they wrap around.
     *
     * @param values The integer values.
     * @return The differences.
     */
    [[nodiscard]] static IntValues compressIntValues(const IntValues& values);

    /**
     * @brief Implements the algorithm CompressDoubleValues of the pcore specification: the values are stored unchanged.
     * @param values The double values.
     * @return A copy of the values.
     */
    [[nodiscard]] static DoubleValues compressDoubleValues(const DoubleValues& values);
  };
}  // namespace PCore

#endif  // PCORE_CPP_SENSORCOMPRESSOR_H
