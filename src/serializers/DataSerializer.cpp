//
// Created by Steve Merschel on 30.04.25.
//

#include "serializers/DataSerializer.h"
#include "serializers/MetadataSerializer.h"
#include "serializers/SensorSerializer.h"
#include "serializers/TimestampsSerializer.h"
#include "Exceptions.h"

using namespace PCore;

void DataSerializer::serialize(DataPb* dataPb, const Data& data) {

  DataSerializer::validate(data);

  auto* metadataPb = dataPb->mutable_metadata();
  MetadataSerializer::serialize(metadataPb, data.metadata);

  if (data.timestampsHolds<UnixTimestamps>()) {
    auto* compressedTimestampsContainerPb = dataPb->mutable_compressed_timestamps_container();
    TimestampsSerializer::serialize(compressedTimestampsContainerPb, std::get<UnixTimestamps>(*data.timestamps));
  }

  for ( const auto& sensor : data.sensors) {
    auto* sensorPb = dataPb->add_sensors();
    SensorSerializer::serialize(sensorPb, sensor);
  }

}

void DataSerializer::validate(const Data& data) {

  // case !data.timestampsHolds<UnixTimestamps>() && data.sensors.empty()
  // means data are empty, every thing is fine.

  if (!data.timestampsHolds<UnixTimestamps>() && !data.sensors.empty()) {
    throw InvalidDataException("DataSerializer::validate", "Data must be hold unix timestamps if its have sensor data"); // todo unittest
  }

  if (data.timestampsHolds<UnixTimestamps>() && data.sensors.empty()) {
    throw InvalidDataException("DataSerializer::validate", "Data must be have sensor data if its hold unix timestamps"); // todo unittest
  }

  if (data.timestampsHolds<UnixTimestamps>() && !data.sensors.empty()) {
    const auto numberOfUnixTimestamps = std::get<UnixTimestamps>(*data.timestamps).size();
    for ( const auto& sensor : data.sensors) {
      if (sensor.valuesHolds<IntValues>()) {
        const auto values = std::get<IntValues>(*sensor.values);
        if (values.size() != numberOfUnixTimestamps) {
          throw InvalidDataException("DataSerializer::validate", "Number of unix timestamps should be equal to the number of data points");
        }
      }
      if (sensor.valuesHolds<DoubleValues>()) {
        const auto values = std::get<DoubleValues>(*sensor.values);
        if (values.size() != numberOfUnixTimestamps) {
          throw InvalidDataException("DataSerializer::validate", "Number of unix timestamps should be equal to the number of data points");
        }
      }
    }
  }
}
