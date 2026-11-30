/*

Created by Steve Merschel 2026

Copyright © 2026 PREVENTICUS GmbH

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

#include "tools/converter/Converter.h"
#include <google/protobuf/util/json_util.h>
#include <limits>
#include <nlohmann/json.hpp>
#include "Exceptions.h"
#include "compressor/DataCompressor.h"
#include "decompressor/DataDecompressor.h"
#include "decompressor/MetadataDecompressor.h"
#include "tools/inspector/Inspector.h"

using namespace PCore;
using Json = nlohmann::json;
using OrderedJson = nlohmann::ordered_json;

namespace {
  const std::string ACCELEROMETER_TYPE_PREFIX = "TYPE_";
  const std::string COLOR_PREFIX = "COLOR_";
  const std::string INT_VALUES_CONTAINER = "intValuesContainer";
  const std::string DOUBLE_VALUES_CONTAINER = "doubleValuesContainer";

  std::string dump(const OrderedJson& json, const int indent) {
    // invalid UTF-8 in strings (e.g. a device name of a damaged file) is replaced instead of failing
    return json.dump(indent > 0 ? indent : -1, ' ', false, OrderedJson::error_handler_t::replace);
  }

  /*
   * Writing the decompressed form
   */

  // enum names of the decompressed form have no prefix, e.g. "X_COORDINATE" and "GREEN"
  std::string withoutPrefix(const std::string& name, const std::string& prefix) {
    return name.rfind(prefix, 0) == 0 ? name.substr(prefix.size()) : name;
  }

  OrderedJson versionToJson(const Version& version) {
    return OrderedJson{{"major", version.major}, {"minor", version.minor}, {"patch", version.patch}};
  }

  OrderedJson metadataToJson(const Metadata& metadata) {
    OrderedJson json{{"timezoneOffsetMin", metadata.timezoneOffsetInMin}};
    if (metadata.pcoreVersion.has_value()) {
      json["pcoreVersion"] = versionToJson(*metadata.pcoreVersion);
    }
    if (metadata.device.has_value()) {
      OrderedJson device{{"name", metadata.device->name}, {"manufacturer", metadata.device->manufacturer}, {"id", metadata.device->id}};
      if (metadata.device->firmwareVersion.has_value()) {
        device["firmwareVersion"] = versionToJson(*metadata.device->firmwareVersion);
      }
      json["device"] = device;
    }
    return json;
  }

  // Sensors without sensor type can occur in decompressed legacy files; they are written without it.
  OrderedJson sensorToJson(const Sensor& sensor) {
    OrderedJson json;
    if (sensor.valuesHolds<IntValues>()) {
      json["valuesType"] = INT_VALUES_CONTAINER;
      json["values"] = std::get<IntValues>(*sensor.values);
    } else if (sensor.valuesHolds<DoubleValues>()) {
      json["valuesType"] = DOUBLE_VALUES_CONTAINER;
      json["values"] = std::get<DoubleValues>(*sensor.values);
    } else {
      // unreachable, since the validation rejects sensors without values before
      throw InvalidDataException("Converter::convertToJson", "Sensor values must be intValuesContainer or doubleValuesContainer");
    }

    if (sensor.typeHolds<Accelerometer>()) {
      const auto& accelerometer = std::get<Accelerometer>(*sensor.type);
      OrderedJson accelerometerJson;
      const auto& typeName = com::preventicus::pcore::Data_Sensor_Accelerometer_Type_Name(accelerometer.type);
      // an enum value unknown to this library has no name and is left out, as in pcore_ts
      if (!typeName.empty()) {
        accelerometerJson["type"] = withoutPrefix(typeName, ACCELEROMETER_TYPE_PREFIX);
      }
      accelerometerJson["channel"] = accelerometer.channel;
      json["accelerometer"] = accelerometerJson;
    }
    if (sensor.typeHolds<Photoplethysmograph>()) {
      const auto& photoplethysmograph = std::get<Photoplethysmograph>(*sensor.type);
      OrderedJson photoplethysmographJson = OrderedJson::object();
      if (photoplethysmograph.lightHolds<Wavelength>()) {
        photoplethysmographJson["wavelengthNm"] = std::get<Wavelength>(*photoplethysmograph.light);
      }
      if (photoplethysmograph.lightHolds<Color>()) {
        const auto& colorName = com::preventicus::pcore::Data_Sensor_Photoplethysmograph_Color_Name(std::get<Color>(*photoplethysmograph.light));
        if (!colorName.empty()) {
          photoplethysmographJson["color"] = withoutPrefix(colorName, COLOR_PREFIX);
        }
      }
      photoplethysmographJson["channel"] = photoplethysmograph.channel;
      json["photoplethysmograph"] = photoplethysmographJson;
    }
    if (sensor.typeHolds<Electrocardiogram>()) {
      json["electrocardiogram"] = OrderedJson{{"channel", std::get<Electrocardiogram>(*sensor.type).channel}};
    }
    return json;
  }

  /*
   * Reading the decompressed form
   */

  const char* const READ_FUNCTION = "Converter::convertFromJson";

  bool isNumberArray(const Json& json) {
    return json.is_array() && std::all_of(json.begin(), json.end(), [](const Json& element) { return element.is_number(); });
  }

  bool isOptional(const Json& object, const char* key, const Json::value_t type) {
    if (!object.contains(key)) {
      return true;
    }
    const auto& value = object[key];
    if (type == Json::value_t::number_integer) {
      return value.is_number();
    }
    return value.type() == type;
  }

  /*
   * Checks that the timestamps and sensors of decompressed JSON have the shape written by convertToJson.
   * The metadata is read with the protobuf JSON parser.
   */
  void checkDecompressed(const Json& json) {
    if (!json.contains("timestamps") || !isNumberArray(json["timestamps"])) {
      throw InvalidDataException(READ_FUNCTION, "timestamps must be an array of numbers");
    }
    if (!json.contains("sensors") || !json["sensors"].is_array()) {
      throw InvalidDataException(READ_FUNCTION, "sensors must be an array");
    }
    for (const auto& sensor : json["sensors"]) {
      if (!sensor.is_object() || !sensor.contains("valuesType") || !sensor["valuesType"].is_string() || !sensor.contains("values") || !isNumberArray(sensor["values"])) {
        throw InvalidDataException(READ_FUNCTION, "every sensor must hold valuesType and an array of numbers as values");
      }
      const auto numberOfSensorTypes = sensor.count("photoplethysmograph") + sensor.count("accelerometer") + sensor.count("electrocardiogram");
      if (numberOfSensorTypes > 1) {
        throw InvalidDataException(READ_FUNCTION, "a sensor must not hold more than one sensor type");
      }
      if (sensor.contains("photoplethysmograph")) {
        const auto& photoplethysmograph = sensor["photoplethysmograph"];
        if (!photoplethysmograph.is_object() || !isOptional(photoplethysmograph, "color", Json::value_t::string) || !isOptional(photoplethysmograph, "wavelengthNm", Json::value_t::number_integer) ||
            !isOptional(photoplethysmograph, "channel", Json::value_t::number_integer)) {
          throw InvalidDataException(READ_FUNCTION, "photoplethysmograph is malformed");
        }
        if (photoplethysmograph.contains("color") && photoplethysmograph.contains("wavelengthNm")) {
          throw InvalidDataException(READ_FUNCTION, "photoplethysmograph must not hold both color and wavelengthNm");
        }
      }
      if (sensor.contains("accelerometer")) {
        const auto& accelerometer = sensor["accelerometer"];
        if (!accelerometer.is_object() || !isOptional(accelerometer, "type", Json::value_t::string) || !isOptional(accelerometer, "channel", Json::value_t::number_integer)) {
          throw InvalidDataException(READ_FUNCTION, "accelerometer is malformed");
        }
      }
      if (sensor.contains("electrocardiogram")) {
        const auto& electrocardiogram = sensor["electrocardiogram"];
        if (!electrocardiogram.is_object() || !isOptional(electrocardiogram, "channel", Json::value_t::number_integer)) {
          throw InvalidDataException(READ_FUNCTION, "electrocardiogram is malformed");
        }
      }
    }
  }

  // C++-specific: a JSON number is not limited to the types of this library, so integers are checked when they are read
  int64_t toInt64(const Json& value, const std::string& what) {
    if (value.is_number_unsigned() && value.get<uint64_t>() > static_cast<uint64_t>(std::numeric_limits<int64_t>::max())) {
      throw WrongValueException(READ_FUNCTION, what + " must fit into int64");
    }
    if (!value.is_number_integer()) {
      throw WrongValueException(READ_FUNCTION, what + " must be integers");
    }
    return value.get<int64_t>();
  }

  uint32_t toUint32(const Json& value, const std::string& what) {
    if (!value.is_number_unsigned() || value.get<uint64_t>() > std::numeric_limits<uint32_t>::max()) {
      throw WrongValueException(READ_FUNCTION, what + " must be an unsigned 32-bit integer");
    }
    return value.get<uint32_t>();
  }

  // Returns the enum value with the given name (without prefix), or 0 (UNSPECIFIED) for an unknown name,
  // which is then rejected by the validation of the allowed sensor values.
  template <typename Enum, typename ParseFunction>
  Enum parseEnum(const std::string& name, const std::string& prefix, ParseFunction parse) {
    Enum value;
    if (name.rfind(prefix, 0) == 0 || !parse(prefix + name, &value)) {
      return static_cast<Enum>(0);
    }
    return value;
  }

  std::optional<Metadata> parseMetadata(const Json& json) {
    if (!json.contains("metadata")) {
      return std::nullopt;
    }
    if (!json["metadata"].is_object()) {
      throw InvalidDataException(READ_FUNCTION, "metadata must be an object");
    }
    MetadataPb metadataPb;
    google::protobuf::util::JsonParseOptions options;
    options.ignore_unknown_fields = true;
    const auto status = google::protobuf::util::JsonStringToMessage(json["metadata"].dump(), &metadataPb, options);
    if (!status.ok()) {
      throw InvalidDataException(READ_FUNCTION, "metadata is malformed (" + status.ToString() + ")");
    }
    Metadata metadata;
    MetadataDecompressor::decompress(metadata, metadataPb);
    return metadata;
  }

  // Missing channel fields (e.g. in JSON written before they existed) default to 0.
  Sensor sensorFromJson(const Json& json) {
    Sensor sensor;
    const auto& valuesType = json["valuesType"].get_ref<const std::string&>();
    if (valuesType == INT_VALUES_CONTAINER) {
      IntValues values;
      for (const auto& value : json["values"]) {
        values.push_back(toInt64(value, "Integer values"));
      }
      sensor.values = values;
    } else if (valuesType == DOUBLE_VALUES_CONTAINER) {
      sensor.values = json["values"].get<DoubleValues>();
    } else {
      throw InvalidDataException(READ_FUNCTION, "Unsupported sensor value type: " + valuesType);
    }

    const auto channel = [](const Json& typeJson) { return typeJson.contains("channel") ? toUint32(typeJson["channel"], "Sensor channel") : Channel{0}; };
    if (json.contains("accelerometer")) {
      const auto& accelerometerJson = json["accelerometer"];
      const auto type = accelerometerJson.value("type", std::string());
      sensor.type = Accelerometer{parseEnum<AccelerometerType>(type, ACCELEROMETER_TYPE_PREFIX, com::preventicus::pcore::Data_Sensor_Accelerometer_Type_Parse), channel(accelerometerJson)};
    } else if (json.contains("electrocardiogram")) {
      sensor.type = Electrocardiogram{channel(json["electrocardiogram"])};
    } else if (json.contains("photoplethysmograph")) {
      const auto& photoplethysmographJson = json["photoplethysmograph"];
      Photoplethysmograph photoplethysmograph;
      if (photoplethysmographJson.contains("color")) {
        photoplethysmograph.light = parseEnum<Color>(photoplethysmographJson["color"].get<std::string>(), COLOR_PREFIX, com::preventicus::pcore::Data_Sensor_Photoplethysmograph_Color_Parse);
      } else if (photoplethysmographJson.contains("wavelengthNm")) {
        photoplethysmograph.light = toUint32(photoplethysmographJson["wavelengthNm"], "Photoplethysmograph wavelength");
      }
      photoplethysmograph.channel = channel(photoplethysmographJson);
      sensor.type = photoplethysmograph;
    }
    return sensor;
  }

  bool isCompressed(const Json& json) {
    return json.contains("compressedTimestampsContainer") || json.contains("compressed_timestamps_container");
  }
}  // namespace

std::string Converter::convertToJson(const DataPb& dataPb, const DataForm dataForm, const int indent) {
  switch (dataForm) {
    case DataForm::Compressed: {
      Inspector::validateCompressed(dataPb);
      std::string json;
      const auto status = google::protobuf::util::MessageToJsonString(dataPb, &json);
      if (!status.ok()) {
        // unreachable: every message can be written as protobuf JSON
        throw InvalidDataException("Converter::convertToJson", "The data cannot be written as JSON (" + status.ToString() + ")");
      }
      // re-indented with nlohmann/json, since protobuf only knows one fixed indentation
      return indent > 0 ? dump(OrderedJson::parse(json), indent) : json;
    }
    case DataForm::Decompressed: {
      const auto data = DataDecompressor::decompress(dataPb);  // validation is done in the decompress method
      OrderedJson json = OrderedJson::object();
      if (data.metadata.has_value()) {
        json["metadata"] = metadataToJson(*data.metadata);
      }
      json["timestamps"] = data.timestamps;
      json["sensors"] = OrderedJson::array();
      for (const auto& sensor : data.sensors) {
        json["sensors"].push_back(sensorToJson(sensor));
      }
      return dump(json, indent);
    }
  }
  // unreachable, all enum values are handled above
  throw InvalidDataException("Converter::convertToJson", "Unknown data form");
}

DataPb Converter::convertFromJson(const std::string& json) {
  Json parsedJson;
  try {
    parsedJson = Json::parse(json);
  } catch (const Json::parse_error&) {
    throw InvalidDataException(READ_FUNCTION, "json is not valid JSON");
  }
  if (!parsedJson.is_object()) {
    throw InvalidDataException(READ_FUNCTION, "json must be an object");
  }

  if (isCompressed(parsedJson)) {
    DataPb dataPb;
    google::protobuf::util::JsonParseOptions options;
    options.ignore_unknown_fields = true;
    const auto status = google::protobuf::util::JsonStringToMessage(json, &dataPb, options);
    if (!status.ok()) {
      throw InvalidDataException(READ_FUNCTION, "json is not compressed pcore data in the protobuf JSON format (" + status.ToString() + ")");
    }
    Inspector::validateCompressed(dataPb);
    return dataPb;
  }

  checkDecompressed(parsedJson);
  Data data;
  data.metadata = parseMetadata(parsedJson);
  for (const auto& timestamp : parsedJson["timestamps"]) {
    data.timestamps.push_back(toInt64(timestamp, "Unix timestamps"));
  }
  for (const auto& sensor : parsedJson["sensors"]) {
    data.sensors.push_back(sensorFromJson(sensor));
  }
  return DataCompressor::compress(data);  // validation is done in the compress method
}
