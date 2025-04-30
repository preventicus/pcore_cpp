//
// Created by Steve Merschel on 30.04.25.
//

#include "deserializers/DataDeserializer.h"
#include "deserializers/MetadataDeserializer.h"
#include "deserializers/SensorDeserializer.h"
#include "deserializers/TimestampsDeserializer.h"

using namespace PCore;

void DataDeserializer::deserialize(Data& data, const DataPb& dataPb) {

  Metadata metaData;
  MetadataDeserializer::deserialize(metaData, dataPb.metadata());
  data.metadata = metaData;

  if (dataPb.has_compressed_timestamps_container()) {
    UnixTimestamps unixTimestamps;
    TimestampsDeserializer::deserialize(unixTimestamps, dataPb.compressed_timestamps_container());
    data.timestamps = unixTimestamps;
  }

  for ( const auto& sensorPb : dataPb.sensors()) {
    Sensor sensor;
    SensorDeserializer::deserialize(sensor, sensorPb);
    data.sensors.push_back(sensor);
  }

}