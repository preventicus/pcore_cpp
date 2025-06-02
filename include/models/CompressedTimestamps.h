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

#ifndef PCORE_CPP_COMPRESSED_TIMESTAMPS_H
#define PCORE_CPP_COMPRESSED_TIMESTAMPS_H

#include "Durations.h"
#include "UnixTimestamp.h"

using namespace PCore;

namespace PCore {

  /**
   * @typedef SectionsSizes
   * @brief Alias for a vector of type size_t data's.
   *
   * The `SectionsSizes` type is a vector of size_t that represents the sizes of a section.
   */
  using SectionsSizes = std::vector<size_t>;


  /**
   * @struct CompressedTimestamps
   * @brief Represents a structure for storing compressed Timestamps.
   *
   * This structure contains the following members:
   * - firstUnixTimestampInMs: The first Unix timestamp in milliseconds.
   * - outerSectionsDurationsInMs: The Duration between outer sections in milliseconds.
   * - innerSectionsDurationsInMs: The Duration between inner sections in milliseconds.
   * - SectionsSizes: The size of sections.
   */
  struct CompressedTimestamps {
    UnixTimestamp firstUnixTimestampInMs = 0;
    Durations outerSectionsDurationsInMs = {};
    Durations innerSectionsDurationsInMs = {};
    SectionsSizes sectionsSizes = {};
  };
}  // namespace PCore

#endif  // PCORE_CPP_COMPRESSED_TIMESTAMPS_H
