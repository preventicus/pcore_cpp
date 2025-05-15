//
// Created by Steve Merschel on 30.04.25.
//

#include <numeric>
#include "Exceptions.h"
#include "decompressor/DataDecompressor.h"
#include "decompressor/MetadataDecompressor.h"
#include "decompressor/SensorDecompressor.h"
#include "decompressor/TimestampsDecompressor.h"

using namespace PCore;

void DataDecompressor::decompress(Data& data, const DataPb& dataPb) {
  DataDecompressor::validate(dataPb);

  Metadata metaData;
  MetadataDecompressor::decompress(metaData, dataPb.metadata());
  data.metadata = metaData;

  if (dataPb.has_compressed_timestamps_container()) {
    UnixTimestamps unixTimestamps;
    TimestampsDecompressor::decompress(unixTimestamps, dataPb.compressed_timestamps_container());
    data.timestamps = unixTimestamps;
  }

  for ( const auto& sensorPb : dataPb.sensors()) {
    Sensor sensor;
    SensorDecompressor::decompress(sensor, sensorPb);
    data.sensors.push_back(sensor);
  }

}

void DataDecompressor::validate(const DataPb& dataPb) {

  // case !data.timestampsHolds<UnixTimestamps>() && data.sensors.empty()
  // means data are empty, every thing is fine.

  if (dataPb.has_compressed_timestamps_container() && dataPb.sensors().empty()) {
    throw InvalidDataException("DataDecompressor::validate", "Data must be have sensor data if its hold timestamps");
  }

  if (!dataPb.has_compressed_timestamps_container() && !dataPb.sensors().empty()) {
    throw InvalidDataException("DataDecompressor::validate", "Data must be hold timestamps if its have sensor data");
  }

  if (dataPb.has_compressed_timestamps_container() && !dataPb.sensors().empty()) {

    const auto outerSectionsDurations = dataPb.compressed_timestamps_container().outer_sections_durations_ms();
    const auto innerSectionsDurations = dataPb.compressed_timestamps_container().inner_sections_durations_ms();
    const auto sectionsSizes = dataPb.compressed_timestamps_container().sections_sizes();

    const auto sizeOuter = outerSectionsDurations.size();
    const auto sizeInner = innerSectionsDurations.size();
    const auto sizeSizes = sectionsSizes.size();

    if (sizeOuter != sizeInner || sizeInner != sizeSizes) {
      throw InvalidDataException("DataDecompressor::validate", "Vectors in compressed_timestamps_container must have the same length");
    }

    if (sizeSizes == 0) {
      return;
    }

    if (outerSectionsDurations[0] != 0) {
      throw InvalidDataException("DataDecompressor::validate", "First value in outer_sections_durations_ms must always be 0");
    }
    for (int i = 1; i < sizeSizes; i++ ) {
      if (outerSectionsDurations[i] == 0) {
        throw InvalidDataException("DataDecompressor::validate", "Any value in outer_sections_durations_ms in pos >= 1 can not be 0");
      }
    }

    for (int i = 0; i < sizeSizes - 1; i++ ) {
      if (innerSectionsDurations[i] == 0) {
        throw InvalidDataException("DataDecompressor::validate", "Any except the last value in inner_sections_durations_ms can not be 0");
      }
    }

    for (int i = 0; i < sizeSizes; i++ ) {
      if (sectionsSizes[i] == 0) {
        throw InvalidDataException("DataDecompressor::validate", "Any value in sections_sizes can not be 0");
      }
    }

    const auto numberOfUnixTimestamps = std::accumulate(dataPb.compressed_timestamps_container().sections_sizes().begin(), dataPb.compressed_timestamps_container().sections_sizes().end(), static_cast<size_t>(0));

    if (numberOfUnixTimestamps == 1) {
      if (innerSectionsDurations[0] != 0) {
        throw InvalidDataException("DataDecompressor::validate", "inner_sections_durations_ms must not equal to 0 if only one unix timestamp");
      }
    }

    for (const auto& sensor : dataPb.sensors()) {
      if (sensor.has_double_values_container()) {
        if (sensor.double_values_container().values_size() != numberOfUnixTimestamps) {
          throw InvalidDataException("DataDecompressor::validate", "Sensor data must have the same length as unix timestamps");
        }
      }
      if (sensor.has_int_values_container()) {
        if (sensor.int_values_container().values_size() != numberOfUnixTimestamps) {
          throw InvalidDataException("DataDecompressor::validate", "Sensor data must have the same length as unix timestamps");
        }
      }
    }
  }
}