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

#ifndef PCORE_CPP_PROTOBUFDEFINITIONS_H
#define PCORE_CPP_PROTOBUFDEFINITIONS_H
#include "pcore.pb.h"

namespace PCore {
  /**
   * @typedef DataPb
   * @brief Short for com::preventicus::pcore::Data
   */
  using DataPb = com::preventicus::pcore::Data;

  /**
   * @typedef HeaderPb
   * @brief Short for com::preventicus::pcore::Header
   */
  using HeaderPb = com::preventicus::pcore::Header;

  /**
   * @typedef VersionPb
   * @brief Short for com::preventicus::pcore::Version
   */
  using VersionPb = com::preventicus::pcore::Version;

  /**
   * @typedef BodyPb
   * @brief Short for com::preventicus::pcore::Body
   */
  using BodyPb = com::preventicus::pcore::Body;

  /**
   * @typedef SensorPb
   * @brief Short for com::preventicus::pcore::Body_Sensor
   */
  using SensorPb = com::preventicus::pcore::Body_Sensor;

  /**
   * @typedef CompressedTimestampsContainerPb
   * @brief Short for com::preventicus::pcore::Body_Sensor_CompressedTimestampsContainer
   */
  using CompressedTimestampsContainerPb = com::preventicus::pcore::Body_Sensor_CompressedTimestampsContainer;

  /**
   * @typedef UncompressedTimestampsContainerPb
   * @brief Short for com::preventicus::pcore::Body_Sensor_UncompressedTimestampsContainer
   */
  using UncompressedTimestampsContainerPb = com::preventicus::pcore::Body_Sensor_UncompressedTimestampsContainer;

  /**
   * @typedef PhotoplethysmographPb
   * @brief Short for com::preventicus::pcore::Body_Sensor_Photoplethysmograph
   */
  using PhotoplethysmographPb = com::preventicus::pcore::Body_Sensor_Photoplethysmograph;

  /**
   * @typedef PhotoplethysmographContainerPb
   * @brief Short for com::preventicus::pcore::Body_Sensor_PhotoplethysmographContainer
   */
  using PhotoplethysmographContainerPb = com::preventicus::pcore::Body_Sensor_PhotoplethysmographContainer;

  /**
   * @typedef AccelerometerPb
   * @brief Short for com::preventicus::pcore::Body_Sensor_Accelerometer
   */
  using AccelerometerPb = com::preventicus::pcore::Body_Sensor_Accelerometer;

  /**
   * @typedef AccelerometerContainerPb
   * @brief Short for com::preventicus::pcore::Body_Sensor_AccelerometerContainer
   */
  using AccelerometerContainerPb = com::preventicus::pcore::Body_Sensor_AccelerometerContainer;

  /**
   * @typedef UncompressedValuesContainerPb
   * @brief Short for com::preventicus::pcore::Body_Sensor_UncompressedValuesContainer
   */
  using UncompressedValuesContainerPb = com::preventicus::pcore::Body_Sensor_UncompressedValuesContainer;

  /**
   * @typedef CompressedValuesContainerPb
   * @brief Short for com::preventicus::pcore::Body_Sensor_CompressedValuesContainer
   */
  using CompressedValuesContainerPb = com::preventicus::pcore::Body_Sensor_CompressedValuesContainer;

  /**
   * @typedef UnixTimestampsPb
   * @brief Short for google::protobuf::RepeatedField<uint64_t>
   */
  using UnixTimestampsPb = google::protobuf::RepeatedField<uint64_t>;

  /**
   * @typedef CompressedValuesPb
   * @brief Short for google::protobuf::RepeatedField<int32_t>
   */
  using CompressedValuesPb = google::protobuf::RepeatedField<int32_t>;

  /**
   * @typedef UncompressedValuesPb
   * @brief Short for google::protobuf::RepeatedField<uint32_t>
   */
  using UncompressedValuesPb = google::protobuf::RepeatedField<uint32_t>;
}  // namespace PCore
#endif  // PCORE_CPP_PROTOBUFDEFINITIONS_H
