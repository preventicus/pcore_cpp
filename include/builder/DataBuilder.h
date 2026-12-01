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

#ifndef PCORE_CPP_DATABUILDER_H
#define PCORE_CPP_DATABUILDER_H

#include <utility>
#include "models/Data.h"

namespace PCore {
  /**
   * @class DataBuilder
   * @brief Builds Data step by step, e.g. DataBuilder().withTimestamps({1000, 1010}).withSensor(sensor).build().
   */
  class DataBuilder {
   public:
    /**
     * @brief Sets the metadata.
     * @param metadata The metadata.
     * @return The builder for chaining.
     */
    DataBuilder& withMetadata(Metadata metadata) &;
    /** @brief The same for a temporary builder, so that build() can move the result out (see build() &&). @return The builder as temporary. */
    DataBuilder&& withMetadata(Metadata metadata) && { return std::move(withMetadata(std::move(metadata))); }

    /**
     * @brief Sets the timestamps.
     * @param timestamps The strictly increasing Unix timestamps in milliseconds.
     * @return The builder for chaining.
     */
    DataBuilder& withTimestamps(UnixTimestamps timestamps) &;
    /** @brief The same for a temporary builder, so that build() can move the result out (see build() &&). @return The builder as temporary. */
    DataBuilder&& withTimestamps(UnixTimestamps timestamps) && { return std::move(withTimestamps(std::move(timestamps))); }

    /**
     * @brief Replaces the sensors.
     * @param sensors The sensors.
     * @return The builder for chaining.
     */
    DataBuilder& withSensors(Sensors sensors) &;
    /** @brief The same for a temporary builder, so that build() can move the result out (see build() &&). @return The builder as temporary. */
    DataBuilder&& withSensors(Sensors sensors) && { return std::move(withSensors(std::move(sensors))); }

    /**
     * @brief Adds a sensor.
     * @param sensor The sensor.
     * @return The builder for chaining.
     */
    DataBuilder& withSensor(Sensor sensor) &;
    /** @brief The same for a temporary builder, so that build() can move the result out (see build() &&). @return The builder as temporary. */
    DataBuilder&& withSensor(Sensor sensor) && { return std::move(withSensor(std::move(sensor))); }

    /**
     * @brief Returns the built data. It is a copy, so later changes to the builder do not affect it.
     * @return The data.
     */
    [[nodiscard]] Data build() const&;

    /**
     * @brief Returns the built data of a temporary builder, e.g. DataBuilder().….build(): it is moved out instead of copied.
     * @return The data.
     */
    [[nodiscard]] Data build() &&;

   private:
    Data data;
  };
}  // namespace PCore

#endif  // PCORE_CPP_DATABUILDER_H
