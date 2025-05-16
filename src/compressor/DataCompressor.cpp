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

#include "compressor/DataCompressor.h"
#include "Exceptions.h"
#include "compressor/MetadataCompressor.h"
#include "compressor/SensorCompressor.h"
#include "compressor/TimestampsCompressor.h"

using namespace PCore;

void DataCompressor::compress(DataPb* dataPb, const Data& data) {
  DataCompressor::validate(data);

  auto* metadataPb = dataPb->mutable_metadata();
  MetadataCompressor::compress(metadataPb, data.metadata);

  if (data.timestampsHolds<UnixTimestamps>()) {
    auto* compressedTimestampsContainerPb = dataPb->mutable_compressed_timestamps_container();
    TimestampsCompressor::compress(compressedTimestampsContainerPb, std::get<UnixTimestamps>(*data.timestamps));
  }

  for ( const auto& sensor : data.sensors) {
    auto* sensorPb = dataPb->add_sensors();
    SensorCompressor::compress(sensorPb, sensor);
  }

}

void DataCompressor::validate(const Data& data) {

  // case !data.timestampsHolds<UnixTimestamps>() && data.sensors.empty()
  // means data are empty, every thing is fine.

  if (!data.timestampsHolds<UnixTimestamps>() && !data.sensors.empty()) {
    throw InvalidDataException("DataCompressor::validate", "Data must be hold unix timestamps if its have sensor data");
  }

  if (data.timestampsHolds<UnixTimestamps>() && data.sensors.empty()) {
    throw InvalidDataException("DataCompressor::validate", "Data must be have sensor data if its hold unix timestamps");
  }

  if (data.timestampsHolds<UnixTimestamps>() && !data.sensors.empty()) {
    const auto numberOfUnixTimestamps = std::get<UnixTimestamps>(*data.timestamps).size();
    for ( const auto& sensor : data.sensors) {
      if (sensor.valuesHolds<IntValues>()) {
        const auto values = std::get<IntValues>(*sensor.values);
        if (values.size() != numberOfUnixTimestamps) {
          throw InvalidDataException("DataCompressor::validate", "Number of unix timestamps should be equal to the number of data points");
        }
      }
      if (sensor.valuesHolds<DoubleValues>()) {
        const auto values = std::get<DoubleValues>(*sensor.values);
        if (values.size() != numberOfUnixTimestamps) {
          throw InvalidDataException("DataCompressor::validate", "Number of unix timestamps should be equal to the number of data points");
        }
      }
    }
  }
}
