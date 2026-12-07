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

#ifndef PCORE_CPP_EXCEPTIONS_H
#define PCORE_CPP_EXCEPTIONS_H

#include <exception>
#include <string>

namespace PCore {
  /**
   * @class Exception
   * @brief Base class of the exceptions that are thrown when data violates the pcore validation rules.
   *
   * The message has the form "<function name>: <message>".
   */
  class Exception : public std::exception {
   public:
    /**
     * @brief Returns the message of the exception.
     * @return The message as a null-terminated character array.
     */
    [[nodiscard]] const char* what() const noexcept final { return message.c_str(); }

    /**
     * @brief Returns the name of the function that threw the exception.
     * @return The function name, e.g. "Inspector::validateCompressed".
     */
    [[nodiscard]] const std::string& getFunctionName() const noexcept { return functionName; }

   protected:
    /**
     * @brief Constructs an exception.
     * @param functionName The name of the function that throws the exception.
     * @param message The description of the error.
     */
    Exception(const std::string& functionName, const std::string& message) : functionName(functionName), message(functionName + ": " + message) {}

   private:
    std::string functionName;
    std::string message;
  };

  /**
   * @class InvalidDataException
   * @brief The data is structurally inconsistent (missing parts, mismatching lengths, timestamps that are not strictly increasing, ...).
   */
  class InvalidDataException : public Exception {
   public:
    /**
     * @brief Constructs an InvalidDataException.
     * @param functionName The name of the function that throws the exception.
     * @param message The description of the error.
     */
    InvalidDataException(const std::string& functionName, const std::string& message) : Exception(functionName, message) {}
  };

  /**
   * @class WrongValueException
   * @brief A single value is outside of its allowed range.
   */
  class WrongValueException : public Exception {
   public:
    /**
     * @brief Constructs a WrongValueException.
     * @param functionName The name of the function that throws the exception.
     * @param message The description of the error.
     */
    WrongValueException(const std::string& functionName, const std::string& message) : Exception(functionName, message) {}
  };

  /**
   * @class UnsupportedVersionException
   * @brief The data needs a newer implementation: its version is not supported by the version of the pcore specification that
   * this library implements (version rule of the specification).
   *
   * The data itself may be valid; the remedy is to update the library, not to repair the data.
   */
  class UnsupportedVersionException : public Exception {
   public:
    /**
     * @brief Constructs an UnsupportedVersionException.
     * @param functionName The name of the function that throws the exception.
     * @param message The description of the error.
     */
    UnsupportedVersionException(const std::string& functionName, const std::string& message) : Exception(functionName, message) {}
  };
}  // namespace PCore

#endif  // PCORE_CPP_EXCEPTIONS_H
