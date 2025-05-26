/*

Created by Steve Merschel 2025

Copyright © 2025 PREVENTICUS GmbH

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

#include "ProtoBufDefinitions.h"
#include "models/CompressedTimestamps.h"
#include "models/SectionIdxs.h"

namespace PCore {
  class TimestampsCompressor {
   public:
    /**
     * @brief Compress to the compressedTimestampsContainerPb pointer.
     *
     * This function compresses the given unixTimestamps into compressedTimestampsContainerPb.
     *
     * @param compressedTimestampsContainerPb The pointer to be compressed in.
     * @param unixTimestamps The unixTimestamps to be compressed.
     */
    static void compress(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const UnixTimestamps& unixTimestamps) noexcept;

   private:
    /**
     * @brief Finds the section indexes in the given unixTimestampsInMs object.
     *
     * This function finds the section indexes in the given unixTimestampsInMs object and returns them as a SectionIdxs object.
     *
     * @param unixTimestampsInMs The unixTimestampsInMs object to find section indexes for.
     * @return A SectionIdxs object containing the section indexes.
     */
    [[nodiscard]] static SectionIdxs findSectionIdxs(const UnixTimestamps& unixTimestampsInMs) noexcept;

  };
}
#endif  // PCORE_CPP_TIMESTAMPSCOMPRESSOR_H
