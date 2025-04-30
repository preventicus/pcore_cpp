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

#ifndef PCORE_CPP_COMPRESSEDVALUES_H
#define PCORE_CPP_COMPRESSEDVALUES_H

#include <vector>
#include <variant>
#include <optional>

// using namespace PCore;
namespace PCore {
  /**
   * @typedef Value
   * @brief Alias for the data type int32_t used to represent a compressed value. //todo 32 bit to 64
   *
   * The `Value` type is an 32-bit integer that represents a compressed value of a time dependent parameter.
   * For example this is used for ppg, acc, ecg values.
   */
  using IntValue = int64_t;

  /**
   * @typedef Values
   * @brief Alias for a vector of type int32_t data's.
   *
   * The `Values` type is a vector of 32-bit integers that represents compressed values of a time dependent parameter.
   */
  using IntValues = std::vector<IntValue>;

  using DoubleValue = double; // todo doxygen
  using DoubleValues = std::vector<DoubleValue>;

  using Values = std::optional<std::variant<IntValues, DoubleValues> >;
}  // namespace PCore
#endif  // PCORE_CPP_COMPRESSEDVALUES_H
