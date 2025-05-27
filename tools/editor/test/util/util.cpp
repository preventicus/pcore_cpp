//
// Created by Steve Merschel on 27.05.25.
//

#include "util.h"

bool operator==(const PCore::DataPb& left, const PCore::DataPb& right) {
  if (left.has_metadata() ^ right.has_metadata()) {
    return false;
  }
  if (left.has_metadata()) {
    if (left.metadata().timezone_offset_min() != right.metadata().timezone_offset_min()) {
      return false;
    }
    if (left.metadata().has_device() ^ right.metadata().has_device()) {
      return false;
    }
    if (left.metadata().has_device()) {
      if (left.metadata().device().has_firmware_version() ^ right.metadata().device().has_firmware_version()) {
        return false;
      }
      if (left.metadata().device().has_firmware_version()) {
        if (left.metadata().device().firmware_version().major() != right.metadata().device().firmware_version().major()) {
          return false;
        }
        if (left.metadata().device().firmware_version().minor() != right.metadata().device().firmware_version().minor()) {
          return false;
        }
        if (left.metadata().device().firmware_version().patch() != right.metadata().device().firmware_version().patch()) {
          return false;
        }
      }
      if (left.metadata().device().name() != right.metadata().device().name()) {
        return false;
      }
      if (left.metadata().device().manufacturer() != right.metadata().device().manufacturer()) {
        return false;
      }
      if (left.metadata().device().id() != right.metadata().device().id()) {
        return false;
      }
    }
    if (left.metadata().has_pcore_version() ^ right.metadata().has_pcore_version()) {
      return false;
    }
    if (left.metadata().has_pcore_version()) {
      if (left.metadata().pcore_version().major() != right.metadata().pcore_version().major()) {
        return false;
      }
      if (left.metadata().pcore_version().minor() != right.metadata().pcore_version().minor()) {
        return false;
      }
      if (left.metadata().pcore_version().patch() != right.metadata().pcore_version().patch()) {
        return false;
      }
    }

    if (left.has_compressed_timestamps_container() ^ right.has_compressed_timestamps_container()) {
      return false;
    }

    if (left.has_compressed_timestamps_container()) {
      if (left.compressed_timestamps_container().first_unix_timestamp_ms() != right.compressed_timestamps_container().first_unix_timestamp_ms()) {
        return false;
      }

      if (left.compressed_timestamps_container().sections_sizes_size() != right.compressed_timestamps_container().sections_sizes_size()) {
        return false;
      }
      for (int i = 0; i < left.compressed_timestamps_container().sections_sizes_size(); i++) {
        if (left.compressed_timestamps_container().sections_sizes()[i] != right.compressed_timestamps_container().sections_sizes()[i]) {
          return false;
        }
      }

      if (left.compressed_timestamps_container().inner_sections_durations_ms_size() != right.compressed_timestamps_container().inner_sections_durations_ms_size()) {
        return false;
      }
      for (int i = 0; i < left.compressed_timestamps_container().inner_sections_durations_ms_size(); i++) {
        if (left.compressed_timestamps_container().inner_sections_durations_ms()[i] != right.compressed_timestamps_container().inner_sections_durations_ms()[i]) {
          return false;
        }
      }

      if (left.compressed_timestamps_container().outer_sections_durations_ms_size() != right.compressed_timestamps_container().outer_sections_durations_ms_size()) {
        return false;
      }
      for (int i = 0; i < left.compressed_timestamps_container().outer_sections_durations_ms_size(); i++) {
        if (left.compressed_timestamps_container().outer_sections_durations_ms()[i] != right.compressed_timestamps_container().outer_sections_durations_ms()[i]) {
          return false;
        }
      }
    }

    if (left.sensors_size() != right.sensors_size()) {
      return false;
    }
    for (int i = 0; i < left.sensors_size(); i++) {
      if (left.sensors(i).has_double_values_container() ^ right.sensors(i).has_double_values_container()) {
        return false;
      }
      if (left.sensors(i).double_values_container().values_size() != right.sensors(i).double_values_container().values_size()) {
        return false;
      }
      for (int j = 0; j < left.sensors(i).double_values_container().values_size(); j++) {
        if (left.sensors(i).double_values_container().values()[j] != right.sensors(i).double_values_container().values()[j]) {
          return false;
        }
      }

      if (left.sensors(i).has_int_values_container() ^ right.sensors(i).has_int_values_container()) {
        return false;
      }
      if (left.sensors(i).int_values_container().values_size() != right.sensors(i).int_values_container().values_size()) {
        return false;
      }
      for (int j = 0; j < left.sensors(i).int_values_container().values_size(); j++) {
        if (left.sensors(i).int_values_container().values()[j] != right.sensors(i).int_values_container().values()[j]) {
          return false;
        }
      }

      if (left.sensors(i).has_accelerometer() ^ right.sensors(i).has_accelerometer()) {
        return false;
      }
      if (left.sensors(i).has_accelerometer()) {
        if (left.sensors(i).accelerometer().type() != right.sensors(i).accelerometer().type()) {
          return false;
        }
      }

      if (left.sensors(i).has_electrocardiogram() ^ right.sensors(i).has_electrocardiogram()) {
        return false;
      }
      if (left.sensors(i).has_electrocardiogram()) {
        if (left.sensors(i).electrocardiogram().channel() != right.sensors(i).electrocardiogram().channel()) {
          return false;
        }
      }

      if (left.sensors(i).has_photoplethysmograph() ^ right.sensors(i).has_photoplethysmograph()) {
        return false;
      }
      if (left.sensors(i).has_photoplethysmograph()) {
        if (left.sensors(i).photoplethysmograph().has_color() ^ right.sensors(i).photoplethysmograph().has_color()) {
          return false;
        }
        if (left.sensors(i).photoplethysmograph().has_color()) {
          if (left.sensors(i).photoplethysmograph().color() != right.sensors(i).photoplethysmograph().color()) {
            return false;
          }
        }

        if (left.sensors(i).photoplethysmograph().has_wavelength_nm() ^ right.sensors(i).photoplethysmograph().has_wavelength_nm()) {
          return false;
        }
        if (left.sensors(i).photoplethysmograph().has_wavelength_nm()) {
          if (left.sensors(i).photoplethysmograph().wavelength_nm() != right.sensors(i).photoplethysmograph().wavelength_nm()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

template<typename T>
void build(DataPb* dataPb, const UnixTimestamps& unixTimestamps, const T& values) {
  Data data;
  data.timestamps = unixTimestamps;
  Sensor sensor;
  sensor.values = values;
  data.sensors.push_back(sensor);
  DataCompressor::compress(dataPb, data);
}