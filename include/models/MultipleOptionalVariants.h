//
// Created by Steve Merschel on 27.07.24.
//

#ifndef PCORE_CPP_OPTIONALVARIANTABLE_H
#define PCORE_CPP_OPTIONALVARIANTABLE_H
#include <variant>

//using namespace PCore;

namespace PCore {
  struct MultipleOptionalVariants {
   public: // todo ggf protected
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
