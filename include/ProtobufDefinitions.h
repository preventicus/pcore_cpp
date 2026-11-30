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
   * @typedef MetadataPb
   * @brief Short for com::preventicus::pcore::Data_Metadata
   */
  using MetadataPb = com::preventicus::pcore::Data_Metadata;

  /**
   * @typedef VersionPb
   * @brief Short for com::preventicus::pcore::Version
   */
  using VersionPb = com::preventicus::pcore::Version;

  /**
   * @typedef DevicePb
   * @brief Short for com::preventicus::pcore::Data_Metadata_Device
   */
  using DevicePb = com::preventicus::pcore::Data_Metadata_Device;

  /**
   * @typedef CompressedTimestampsContainerPb
   * @brief Short for com::preventicus::pcore::Data_CompressedTimestampsContainer
   */
  using CompressedTimestampsContainerPb = com::preventicus::pcore::Data_CompressedTimestampsContainer;

  /**
   * @typedef PhotoplethysmographPb
   * @brief Short for com::preventicus::pcore::Data_Sensor_Photoplethysmograph
   */
  using PhotoplethysmographPb = com::preventicus::pcore::Data_Sensor_Photoplethysmograph;

  /**
   * @typedef AccelerometerPb
   * @brief Short for com::preventicus::pcore::Data_Sensor_Accelerometer
   */
  using AccelerometerPb = com::preventicus::pcore::Data_Sensor_Accelerometer;

  /**
   * @typedef ElectrocardiogramPb
   * @brief Short for com::preventicus::pcore::Data_Sensor_Electrocardiogram
   */
  using ElectrocardiogramPb = com::preventicus::pcore::Data_Sensor_Electrocardiogram;

  /**
   * @typedef SensorPb
   * @brief Short for com::preventicus::pcore::Data_Sensor
   */
  using SensorPb = com::preventicus::pcore::Data_Sensor;

  /**
   * @typedef IntValuesContainerPb
   * @brief Short for com::preventicus::pcore::Data_Sensor_IntValuesContainer
   */
  using IntValuesContainerPb = com::preventicus::pcore::Data_Sensor_IntValuesContainer;

  /**
   * @typedef DoubleValuesContainerPb
   * @brief Short for com::preventicus::pcore::Data_Sensor_DoubleValuesContainer
   */
  using DoubleValuesContainerPb = com::preventicus::pcore::Data_Sensor_DoubleValuesContainer;
}  // namespace PCore

#endif  // PCORE_CPP_PROTOBUFDEFINITIONS_H
