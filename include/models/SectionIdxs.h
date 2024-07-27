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

#ifndef PCORE_CPP_SECTION_IDXS_H
#define PCORE_CPP_SECTION_IDXS_H

#include <vector>

namespace PCore {
  /**
   * @typedef sectionIdx
   * @brief Type alias for section index, represented as size_t.
   *
   * sectionIdx is used to represent the index of a section in a container.
   */
  using sectionIdx = size_t;

  /**
   * @typedef sectionIdxs
   * @brief Type alias for a vector section index, represented as size_t.
   *
   * sectionIdxs is used to represent all the indies of all sections in a container.
   */
  using sectionIdxs = std::vector<sectionIdx>;

  /**
   * @typedef sectionIdxPB
   * @brief Type alias for section index in ProtoBuf, represented as int.
   *
   * sectionIdxPB is used to represent the index of a section in a container in ProtoBuf.
   */
  using sectionIdxPB = int;

  /**
   * @typedef sectionIdxsPB
   * @brief Type alias for a vector section index in ProtoBuf, represented as int.
   *
   * sectionIdxsPB is used to represent all the indies of all sections in a container in ProtoBuf.
   */
  using sectionIdxsPB = std::vector<sectionIdxPB>;
}
#endif // PCORE_CPP_SECTION_IDXS_H