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

#ifndef PCORE_CPP_UNIXTIMESTAMP_H
#define PCORE_CPP_UNIXTIMESTAMP_H

#include <cstdint>
#include <vector>

namespace PCore {
  /**
   * @typedef UnixTimestamp
   * @brief A Unix timestamp in milliseconds (UTC).
   *
   * C++-specific: it is a signed 64-bit integer, because the pcore specification demands signed 64-bit arithmetic (pcore_ts
   * uses a JavaScript number, limited to ±(2^53 - 1)). Negative timestamps are rejected when compressing, since
   * first_unix_timestamp_ms is a uint64; decompressed timestamps beyond INT64_MAX are rejected by Inspector::validateCompressed.
   */
  using UnixTimestamp = int64_t;

  /**
   * @typedef UnixTimestamps
   * @brief Strictly increasing Unix timestamps in milliseconds.
   */
  using UnixTimestamps = std::vector<UnixTimestamp>;
}  // namespace PCore

#endif  // PCORE_CPP_UNIXTIMESTAMP_H
