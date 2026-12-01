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

#ifndef PCORE_CPP_TIMESTAMPSCOMPRESSOR_H
#define PCORE_CPP_TIMESTAMPSCOMPRESSOR_H

#include "ProtobufDefinitions.h"
#include "models/CompressedTimestamps.h"
#include "models/SectionIdxs.h"
#include "models/UnixTimestamp.h"

namespace PCore {
  /**
   * @class TimestampsCompressor
   * @brief Compresses Unix timestamps into sections (algorithms FindSectionIndices and CompressTimestamps of the pcore specification).
   */
  class TimestampsCompressor {
   public:
    /**
     * @brief Compresses Unix timestamps into compressedTimestampsContainerPb.
     *
     * The timestamps must be valid according to Inspector::validateDecompressed (strictly increasing, not negative,
     * durations that fit into uint32).
     *
     * @param compressedTimestampsContainerPb The protobuf message to write into; it is cleared first.
     * @param unixTimestamps The strictly increasing Unix timestamps in milliseconds.
     */
    static void compress(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const UnixTimestamps& unixTimestamps);

    /**
     * @brief Implements the algorithm CompressTimestamps of the pcore specification.
     *
     * The timestamps are split into sections with a constant duration between consecutive timestamps. For each section its size,
     * its inner section duration and its outer section duration (distance to the start of the previous section, 0 for the first
     * section) are calculated with 64-bit integers, so that the validation can check whether they fit into uint32.
     *
     * @param unixTimestamps The strictly increasing Unix timestamps in milliseconds.
     * @return The compressed timestamps; empty for empty input.
     */
    [[nodiscard]] static CompressedTimestamps compress(const UnixTimestamps& unixTimestamps);

    /**
     * @brief Implements the algorithm FindSectionIndices of the pcore specification.
     * @param unixTimestamps The strictly increasing Unix timestamps in milliseconds.
     * @return The indices of the timestamps at which a new section starts; empty for empty input.
     */
    [[nodiscard]] static SectionIdxs findSectionIdxs(const UnixTimestamps& unixTimestamps);
  };
}  // namespace PCore

#endif  // PCORE_CPP_TIMESTAMPSCOMPRESSOR_H
