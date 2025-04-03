/*

Created by Steve Merschel 2023

Copyright © 2023 PREVENTICUS GmbH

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
#ifndef PCORE_CPP_DIFFERENCES_H
#define PCORE_CPP_DIFFERENCES_H

#include <vector>

using namespace PCore;

namespace PCore {
  // todo remame to duration
  /**
   * @typedef Difference
   * @brief Alias for the data type uint32_t used to represent the Difference between two Timestamps
   *
   * The `Difference` type is an unsigned 32-bit integer that represents the Difference between two Timestamps.
   * The Difference is defined always as the the Difference between a bigger timestamp minus a smaller timestamp.
   */
  using Difference = uint32_t;

  /**
   * @typedef Differences
   * @brief Alias for a vector of type Difference data's.
   *
   * The `Differences` type is a vector of Difference that represents the difference between two Timestamps.
   */
  using Differences = std::vector<Difference>;
}  // namespace PCore
#endif  // PCORE_CPP_DIFFERENCES_H
