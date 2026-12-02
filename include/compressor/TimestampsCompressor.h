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

#include <cstddef>
#include <cstdint>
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

    /**
     * @brief Calls visit(sectionSize, outerSectionDurationInMs, innerSectionDurationInMs) for every section in order: the loop
     *        of the algorithm CompressTimestamps of the pcore specification, without storing its result.
     *
     * Both compress functions and the check of rule 5 in Inspector::validateDecompressed use it, so that the formula exists
     * only once and the validation does not have to build lists of the sections it only checks. The durations are 64-bit
     * integers; for timestamps that are not strictly increasing and not negative they may have wrapped around.
     *
     * @param unixTimestamps The Unix timestamps in milliseconds.
     * @param visit Called with the size (uint64_t) and the outer and inner duration (int64_t) of each section.
     */
    template <typename Visit>
    static void forEachSection(const UnixTimestamps& unixTimestamps, Visit visit) {
      const auto sectionStartIdxs = findSectionIdxs(unixTimestamps);
      // the first section is its own predecessor, so its outer section duration is 0
      SectionIdx previousStartIdx = 0;
      for (size_t k = 0; k < sectionStartIdxs.size(); k++) {
        const auto startIdx = sectionStartIdxs[k];
        // each section ends where the next one starts, the last one at the end of the list
        const auto endIdx = k + 1 < sectionStartIdxs.size() ? sectionStartIdxs[k + 1] : unixTimestamps.size();
        const uint64_t sectionSize = endIdx - startIdx;
        const int64_t outerSectionDurationInMs = differenceInMs(unixTimestamps[startIdx], unixTimestamps[previousStartIdx]);
        const int64_t innerSectionDurationInMs = sectionSize > 1 ? differenceInMs(unixTimestamps[startIdx + 1], unixTimestamps[startIdx]) : 0;
        visit(sectionSize, outerSectionDurationInMs, innerSectionDurationInMs);
        previousStartIdx = startIdx;
      }
    }

   private:
    /*
     * Returns later - earlier. Calculated unsigned, so that an overflow (excluded by the validation, whose rules 3 and 4
     * guarantee strictly increasing, non-negative timestamps) wraps around instead of being undefined behavior. For every
     * difference that fits into int64, also a negative one, the result is the same as in signed arithmetic.
     */
    static int64_t differenceInMs(const UnixTimestamp later, const UnixTimestamp earlier) noexcept { return static_cast<int64_t>(static_cast<uint64_t>(later) - static_cast<uint64_t>(earlier)); }
  };
}  // namespace PCore

#endif  // PCORE_CPP_TIMESTAMPSCOMPRESSOR_H
