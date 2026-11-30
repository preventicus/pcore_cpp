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

#ifndef PCORE_CPP_VERSION_H
#define PCORE_CPP_VERSION_H

#include <cstdint>

namespace PCore {
  /**
   * @typedef Major
   * @brief The major number of a version.
   */
  using Major = uint32_t;

  /**
   * @typedef Minor
   * @brief The minor number of a version.
   */
  using Minor = uint32_t;

  /**
   * @typedef Patch
   * @brief The patch number of a version.
   */
  using Patch = uint32_t;

  /**
   * @struct Version
   * @brief A version with major, minor and patch number, e.g. of the pcore specification or of a device firmware.
   */
  struct Version {
    Major major = 0;
    Minor minor = 0;
    Patch patch = 0;

    bool operator==(const Version& other) const noexcept { return major == other.major && minor == other.minor && patch == other.patch; }
    bool operator!=(const Version& other) const noexcept { return !(*this == other); }
  };
}  // namespace PCore

#endif  // PCORE_CPP_VERSION_H
