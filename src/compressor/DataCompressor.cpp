//
// Created by Steve Merschel on 30.04.25.
//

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
