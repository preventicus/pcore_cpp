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

#ifndef PCORE_CPP_TIMESTAMPSDECOMPRESSOR_H
#define PCORE_CPP_TIMESTAMPSDECOMPRESSOR_H

#include <cstdint>
#include "ProtobufDefinitions.h"
#include "models/UnixTimestamp.h"

namespace PCore {
  /**
   * @class TimestampsDecompressor
   * @brief Decompresses the sections of a timestamps container into Unix timestamps (algorithm DecompressTimestamps of the pcore specification).
   */
  class TimestampsDecompressor {
   public:
    /**
     * @brief Implements the algorithm DecompressTimestamps of the pcore specification.
     *
     * The container must be valid according to Inspector::validateCompressed, which DataDecompressor::decompress checks
     * first. Otherwise this function trusts the sections sizes: it reserves memory for as many timestamps as they claim, and
     * it reads beyond the vectors if their lengths differ.
     *
     * @param compressedTimestampsContainerPb The compressed timestamps.
     * @return The Unix timestamps in milliseconds.
     */
    [[nodiscard]] static UnixTimestamps decompress(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb);

    /**
     * @brief Decompresses the timestamps into unixTimestamps, which is cleared first. See decompress(const CompressedTimestampsContainerPb&);
     *        the container must also be valid according to Inspector::validateCompressed.
     * @param unixTimestamps The Unix timestamps to write into.
     * @param compressedTimestampsContainerPb The compressed timestamps.
     */
    static void decompress(UnixTimestamps& unixTimestamps, const CompressedTimestampsContainerPb& compressedTimestampsContainerPb);

    /**
     * @brief Returns the number of Unix timestamps that a timestamps container describes, i.e. the sum of its sections sizes.
     *
     * It is calculated with 64 bit, since in 32 bit the sum of manipulated sections sizes could wrap around to a small number.
     * The container does not have to be valid.
     *
     * @param compressedTimestampsContainerPb The compressed timestamps.
     * @return The number of Unix timestamps.
     */
    [[nodiscard]] static uint64_t numberOfUnixTimestamps(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept;
  };
}  // namespace PCore

#endif  // PCORE_CPP_TIMESTAMPSDECOMPRESSOR_H
