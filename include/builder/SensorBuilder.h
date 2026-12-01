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

#ifndef PCORE_CPP_SENSORBUILDER_H
#define PCORE_CPP_SENSORBUILDER_H

#include <utility>
#include "models/Sensor.h"

namespace PCore {
  /**
   * @class SensorBuilder
   * @brief Builds a Sensor step by step, e.g. SensorBuilder().withIntValues({5, 7}).withElectrocardiogramChannel(1).build().
   */
  class SensorBuilder {
   public:
    /**
     * @brief Sets integer values.
     * @param values The integer values.
     * @return The builder for chaining.
     */
    SensorBuilder& withIntValues(IntValues values) &;
    /** @brief The same for a temporary builder, so that build() can move the result out (see build() &&). @return The builder as temporary. */
    SensorBuilder&& withIntValues(IntValues values) && { return std::move(withIntValues(std::move(values))); }

    /**
     * @brief Sets double values.
     * @param values The double values.
     * @return The builder for chaining.
     */
    SensorBuilder& withDoubleValues(DoubleValues values) &;
    /** @brief The same for a temporary builder, so that build() can move the result out (see build() &&). @return The builder as temporary. */
    SensorBuilder&& withDoubleValues(DoubleValues values) && { return std::move(withDoubleValues(std::move(values))); }

    /**
     * @brief Sets the sensor type to a camera-based photoplethysmograph with a color.
     * @param color The color channel of the image sensor.
     * @param channel Distinguishes several photoplethysmographs with the same light (default 0).
     * @return The builder for chaining.
     */
    SensorBuilder& withPhotoplethysmographColor(Color color, Channel channel = 0) &;
    /** @brief The same for a temporary builder, so that build() can move the result out (see build() &&). @return The builder as temporary. */
    SensorBuilder&& withPhotoplethysmographColor(Color color, Channel channel = 0) && { return std::move(withPhotoplethysmographColor(color, channel)); }

    /**
     * @brief Sets the sensor type to an LED-based photoplethysmograph with a wavelength.
     * @param wavelengthNm The wavelength of the LED in nanometers.
     * @param channel Distinguishes several photoplethysmographs with the same light (default 0).
     * @return The builder for chaining.
     */
    SensorBuilder& withPhotoplethysmographWavelength(Wavelength wavelengthNm, Channel channel = 0) &;
    /** @brief The same for a temporary builder, so that build() can move the result out (see build() &&). @return The builder as temporary. */
    SensorBuilder&& withPhotoplethysmographWavelength(Wavelength wavelengthNm, Channel channel = 0) && { return std::move(withPhotoplethysmographWavelength(wavelengthNm, channel)); }

    /**
     * @brief Sets the sensor type to an accelerometer.
     * @param type The accelerometer type (x, y or z coordinate or Euclidean differences norm).
     * @param channel Distinguishes several accelerometers of the same type (default 0).
     * @return The builder for chaining.
     */
    SensorBuilder& withAccelerometerType(AccelerometerType type, Channel channel = 0) &;
    /** @brief The same for a temporary builder, so that build() can move the result out (see build() &&). @return The builder as temporary. */
    SensorBuilder&& withAccelerometerType(AccelerometerType type, Channel channel = 0) && { return std::move(withAccelerometerType(type, channel)); }

    /**
     * @brief Sets the sensor type to an electrocardiogram.
     * @param channel The ECG channel (lead).
     * @return The builder for chaining.
     */
    SensorBuilder& withElectrocardiogramChannel(Channel channel) &;
    /** @brief The same for a temporary builder, so that build() can move the result out (see build() &&). @return The builder as temporary. */
    SensorBuilder&& withElectrocardiogramChannel(Channel channel) && { return std::move(withElectrocardiogramChannel(channel)); }

    /**
     * @brief Returns the built sensor. It is a copy, so later changes to the builder do not affect it.
     * @return The sensor.
     */
    [[nodiscard]] Sensor build() const&;

    /**
     * @brief Returns the built sensor of a temporary builder, e.g. SensorBuilder().….build(): it is moved out instead of copied.
     * @return The sensor.
     */
    [[nodiscard]] Sensor build() &&;

   private:
    Sensor sensor;
  };
}  // namespace PCore

#endif  // PCORE_CPP_SENSORBUILDER_H
