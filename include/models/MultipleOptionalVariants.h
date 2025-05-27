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

#ifndef PCORE_CPP_OPTIONALVARIANTABLE_H
#define PCORE_CPP_OPTIONALVARIANTABLE_H
#include <variant>

namespace PCore {
  struct MultipleOptionalVariants {
   protected:
    /**
     * @brief Check if a given reference to a variant holds a specific type.
     *
     * This function checks if the given reference to a variant holds a specific type.
     * It returns true if the reference holds a value and the value is of the specified type.
     * Otherwise, it returns false.
     *
     * @tparam T The type to check for.
     * @tparam U The type of the variant.
     * @param field A reference to the variant.
     * @return true if the variant holds a value of the specified type, false otherwise.
     */
    template <typename T, typename U>
    [[nodiscard]] bool holds(U& field) const noexcept {
      return field.has_value() && std::holds_alternative<T>(*field);
    }
  };
}  // namespace PCore

#endif  // PCORE_CPP_OPTIONALVARIANTABLE_H
