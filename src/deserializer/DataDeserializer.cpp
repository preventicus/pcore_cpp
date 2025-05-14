//
// Created by Steve Merschel on 30.04.25.
//

#include "deserializers/DataDeserializer.h"
#include "deserializers/MetadataDeserializer.h"
#include "deserializers/SensorDeserializer.h"
#include "deserializers/TimestampsDeserializer.h"
#include "Exceptions.h"
#include <numeric>

using namespace PCore;

void DataDeserializer::deserialize(Data& data, const DataPb& dataPb) {

  DataDeserializer::validate(dataPb);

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

void DataDeserializer::validate(const DataPb& dataPb) {

  // case !data.timestampsHolds<UnixTimestamps>() && data.sensors.empty()
  // means data are empty, every thing is fine.

  if (dataPb.has_compressed_timestamps_container() && dataPb.sensors().empty()) {
    throw InvalidDataException("DataDeserializer::validate", "Data must be have sensor data if its hold timestamps");
  }

  if (!dataPb.has_compressed_timestamps_container() && !dataPb.sensors().empty()) {
    throw InvalidDataException("DataDeserializer::validate", "Data must be hold timestamps if its have sensor data");
  }

  if (dataPb.has_compressed_timestamps_container() && !dataPb.sensors().empty()) {
    const auto sizeOuter = dataPb.compressed_timestamps_container().outer_sections_durations_ms().size();
    const auto sizeInner = dataPb.compressed_timestamps_container().inner_sections_durations_ms().size();
    const auto sizeSizes = dataPb.compressed_timestamps_container().sections_sizes().size();

    if (sizeOuter != sizeInner || sizeInner != sizeSizes) {
      throw InvalidDataException("DataDeserializer::validate", "Vectors in compressed_timestamps_container must have the same length");
    }

    if (sizeSizes == 0) {
      return;
    }

    const auto outerSectionsDurations = dataPb.compressed_timestamps_container().outer_sections_durations_ms();
    const auto innerSectionsDurations = dataPb.compressed_timestamps_container().inner_sections_durations_ms();
    const auto sectionsSizes = dataPb.compressed_timestamps_container().sections_sizes();

    if (outerSectionsDurations[0] != 0) {
      throw InvalidDataException("DataDeserializer::validate", "First value in outer_sections_durations_ms must always be 0");
    }
    for (int i = 1; i < sizeSizes; i++ ) {
      if (outerSectionsDurations[i] == 0) {
        throw InvalidDataException("DataDeserializer::validate", "Any value in outer_sections_durations_ms in pos >= 1 can not be 0");
      }
    }

    for (int i = 0; i < sizeSizes - 1; i++ ) {
      if (innerSectionsDurations[i] == 0) {
        throw InvalidDataException("DataDeserializer::validate", "Any except the last value in inner_sections_durations_ms can not be 0");
      }
    }

    for (int i = 0; i < sizeSizes; i++ ) {
      if (sectionsSizes[i] == 0) {
        throw InvalidDataException("DataDeserializer::validate", "Any value in sections_sizes can not be 0");
      }
    }

    const auto numberOfUnixTimestamps = std::accumulate(dataPb.compressed_timestamps_container().sections_sizes().begin(), dataPb.compressed_timestamps_container().sections_sizes().end(), static_cast<size_t>(0));

    for (const auto& sensor : dataPb.sensors()) {
      if (sensor.has_double_values_container()) {
        if (sensor.double_values_container().values_size() != numberOfUnixTimestamps) {
          throw InvalidDataException("DataDeserializer::validate", "Sensor data must have the same length as unix timestamps");
        }
      }
      if (sensor.has_int_values_container()) {
        if (sensor.int_values_container().values_size() != numberOfUnixTimestamps) {
          throw InvalidDataException("DataDeserializer::validate", "Sensor data must have the same length as unix timestamps");
        }
      }
    }
  }
}