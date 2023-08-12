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

#ifndef PCORE_CPP_PROTOBUFDEFINITIONS_H
#define PCORE_CPP_PROTOBUFDEFINITIONS_H
#include "pcore.pb.h"

namespace PCore {
using DataPb = com::preventicus::pcore::Data;
using HeaderPb = com::preventicus::pcore::Header;
using VersionPb = com::preventicus::pcore::Version;
using BodyPb = com::preventicus::pcore::Body;
using SensorPb = com::preventicus::pcore::Body_Sensor;
using CompressedTimestampsContainerPb = com::preventicus::pcore::Body_Sensor_CompressedTimestampsContainer;
using UncompressedTimestampsContainerPb = com::preventicus::pcore::Body_Sensor_UncompressedTimestampsContainer;
using PhotoplethysmographPb = com::preventicus::pcore::Body_Sensor_Photoplethysmograph;
using PhotoplethysmographContainerPb = com::preventicus::pcore::Body_Sensor_PhotoplethysmographContainer;
using AccelerometerPb = com::preventicus::pcore::Body_Sensor_Accelerometer;
using AccelerometerContainerPb = com::preventicus::pcore::Body_Sensor_AccelerometerContainer;
using UncompressedValuesContainerPb = com::preventicus::pcore::Body_Sensor_UncompressedValuesContainer;
using CompressedValuesContainerPb = com::preventicus::pcore::Body_Sensor_CompressedValuesContainer;
using UnixTimestampsPb = google::protobuf::RepeatedField<uint64_t>;
using CompressedValuesPb = google::protobuf::RepeatedField<int32_t>;
using UncompressedValuesPb = google::protobuf::RepeatedField<uint32_t>;
}
#endif  // PCORE_CPP_PROTOBUFDEFINITIONS_H
