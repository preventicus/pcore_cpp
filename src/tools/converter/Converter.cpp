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
#include <google/protobuf/descriptor.h>
#include <google/protobuf/util/json_util.h>
#include <algorithm>
#include <cmath>
#include <limits>
#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <utility>
#include "Exceptions.h"
#include "compressor/DataCompressor.h"
#include "decompressor/DataDecompressor.h"
#include "decompressor/MetadataDecompressor.h"
#include "tools/inspector/Inspector.h"

using namespace PCore;
using Json = nlohmann::json;
using OrderedJson = nlohmann::ordered_json;

namespace {
  const char* const CONVERT_TO_JSON_FUNCTION_NAME = "Converter::convertToJson";
  const char* const CONVERT_FROM_JSON_FUNCTION_NAME = "Converter::convertFromJson";

  const std::string ACCELEROMETER_TYPE_PREFIX = "TYPE_";
  const std::string COLOR_PREFIX = "COLOR_";
  const std::string COMPRESSED_TIMESTAMPS_CONTAINER = "compressedTimestampsContainer";
  const std::string COMPRESSED_TIMESTAMPS_CONTAINER_PROTO_NAME = "compressed_timestamps_container";
  const std::string INT_VALUES_CONTAINER = "intValuesContainer";
  const std::string DOUBLE_VALUES_CONTAINER = "doubleValuesContainer";

  // C++-specific: doubles are written the nlohmann way, e.g. 3.0 where pcore_ts (JavaScript) writes 3; both libraries read either
  std::string dump(const OrderedJson& json, const int indent) {
    // The validation rejects strings that are not valid UTF-8 before any JSON is written. Should one get here anyway,
    // it is replaced instead of failing.
    return json.dump(indent > 0 ? indent : -1, ' ', false, OrderedJson::error_handler_t::replace);
  }

  /*
   * Writing the decompressed form
   */

  // enum names of the decompressed form have no prefix, e.g. "X_COORDINATE" and "GREEN"
  std::string withoutPrefix(const std::string& name, const std::string& prefix) {
    return name.rfind(prefix, 0) == 0 ? name.substr(prefix.size()) : name;
  }

  /*
   * Returns an enum value for the decompressed form: its name without prefix, or its number if it has no name. A value
   * without name comes from a newer version of the specification (e.g. an accelerometer type 99); it is valid as long as
   * the specification does not restrict it, and writing it as number keeps it, as the protobuf JSON format does.
   */
  template <typename Enum>
  OrderedJson enumToJson(const Enum value, const std::string& name, const std::string& prefix) {
    if (name.empty()) {
      return static_cast<int32_t>(value);
    }
    return withoutPrefix(name, prefix);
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
    // after the device, in the order of the fields of the proto file, as in pcore_ts
    if (metadata.minReaderVersion.has_value()) {
      json["minReaderVersion"] = versionToJson(*metadata.minReaderVersion);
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
      throw InvalidDataException(CONVERT_TO_JSON_FUNCTION_NAME, "Sensor values must be intValuesContainer or doubleValuesContainer");
    }

    if (sensor.typeHolds<Accelerometer>()) {
      const auto& accelerometer = std::get<Accelerometer>(*sensor.type);
      OrderedJson accelerometerJson;
      accelerometerJson["type"] = enumToJson(accelerometer.type, AccelerometerPb::Type_Name(accelerometer.type), ACCELEROMETER_TYPE_PREFIX);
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
        const auto color = std::get<Color>(*photoplethysmograph.light);
        photoplethysmographJson["color"] = enumToJson(color, PhotoplethysmographPb::Color_Name(color), COLOR_PREFIX);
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

  bool isNumberArray(const Json& json) {
    return json.is_array() && std::all_of(json.begin(), json.end(), [](const Json& element) { return element.is_number(); });
  }

  // Every JSON number is accepted here; whether it is an integer of the right size is checked when it is read (toUint32).
  // an enum value is a name or, if it has no name in this library, a number
  bool isAbsentOrEnumValue(const Json& object, const char* key) {
    return !object.contains(key) || object[key].is_string() || object[key].is_number();
  }

  bool isAbsentOrNumber(const Json& object, const char* key) {
    return !object.contains(key) || object[key].is_number();
  }

  /*
   * Checks that the timestamps and sensors of decompressed JSON have the shape written by convertToJson.
   * The metadata is read with the protobuf JSON parser.
   */
  void checkDecompressedJsonShape(const Json& json) {
    if (!json.contains("timestamps") || !isNumberArray(json["timestamps"])) {
      throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "Timestamps must be an array of numbers");
    }
    if (!json.contains("sensors") || !json["sensors"].is_array()) {
      throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "Sensors must be an array");
    }
    for (const auto& sensor : json["sensors"]) {
      if (!sensor.is_object() || !sensor.contains("valuesType") || !sensor["valuesType"].is_string() || !sensor.contains("values") || !isNumberArray(sensor["values"])) {
        throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "Every sensor must hold valuesType and an array of numbers as values");
      }
      const auto numberOfSensorTypes = sensor.count("photoplethysmograph") + sensor.count("accelerometer") + sensor.count("electrocardiogram");
      if (numberOfSensorTypes > 1) {
        throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "A sensor must not hold more than one sensor type");
      }
      if (sensor.contains("photoplethysmograph")) {
        const auto& photoplethysmograph = sensor["photoplethysmograph"];
        if (!photoplethysmograph.is_object() || !isAbsentOrEnumValue(photoplethysmograph, "color") || !isAbsentOrNumber(photoplethysmograph, "wavelengthNm") ||
            !isAbsentOrNumber(photoplethysmograph, "channel")) {
          throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "Photoplethysmograph is malformed");
        }
        if (photoplethysmograph.contains("color") && photoplethysmograph.contains("wavelengthNm")) {
          throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "Photoplethysmograph must not hold both color and wavelengthNm");
        }
      }
      if (sensor.contains("accelerometer")) {
        const auto& accelerometer = sensor["accelerometer"];
        if (!accelerometer.is_object() || !isAbsentOrEnumValue(accelerometer, "type") || !isAbsentOrNumber(accelerometer, "channel")) {
          throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "Accelerometer is malformed");
        }
      }
      if (sensor.contains("electrocardiogram")) {
        const auto& electrocardiogram = sensor["electrocardiogram"];
        if (!electrocardiogram.is_object() || !isAbsentOrNumber(electrocardiogram, "channel")) {
          throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "Electrocardiogram is malformed");
        }
      }
    }
  }

  // the largest integer up to which a double holds every integer exactly
  constexpr double MAX_EXACT_INTEGER_IN_DOUBLE = 9007199254740992.0;  // 2^53

  /*
   * Returns the integer of a JSON number written with a decimal point or an exponent, e.g. 10.0 or 1e1, as JSON of other
   * tools often writes integers (Python writes a float 10.0 as "10.0"), and as pcore_ts reads them. Such a number is read as
   * a double, so it is only accepted up to 2^53, where every integer is still exact: 9007199254740993.0 would silently
   * become 9007199254740992. Integers written without decimal point or exponent are read exactly in the full 64-bit range.
   */
  std::optional<int64_t> integralDouble(const Json& value) {
    if (!value.is_number_float()) {
      return std::nullopt;
    }
    const double number = value.get<double>();
    if (std::trunc(number) != number || std::fabs(number) > MAX_EXACT_INTEGER_IN_DOUBLE) {
      return std::nullopt;
    }
    return static_cast<int64_t>(number);
  }

  // C++-specific: a JSON number is not limited to the types of this library, so integers are checked when they are read
  int64_t toInt64(const Json& value, const std::string& valueName) {
    if (value.is_number_unsigned() && value.get<uint64_t>() > static_cast<uint64_t>(std::numeric_limits<int64_t>::max())) {
      throw WrongValueException(CONVERT_FROM_JSON_FUNCTION_NAME, valueName + " must fit into int64");
    }
    if (value.is_number_integer()) {
      return value.get<int64_t>();
    }
    if (const auto integer = integralDouble(value)) {
      return *integer;
    }
    throw WrongValueException(CONVERT_FROM_JSON_FUNCTION_NAME, valueName + " must be integers (with a decimal point or an exponent only up to 2^53)");
  }

  // C++-specific: as toInt64, for channel and wavelength, which are uint32 in protobuf
  uint32_t toUint32(const Json& value, const std::string& valueName) {
    std::optional<int64_t> integer = integralDouble(value);
    if (value.is_number_unsigned() && value.get<uint64_t>() <= std::numeric_limits<uint32_t>::max()) {
      integer = static_cast<int64_t>(value.get<uint64_t>());
    }
    if (!integer.has_value() || *integer < 0 || *integer > std::numeric_limits<uint32_t>::max()) {
      throw WrongValueException(CONVERT_FROM_JSON_FUNCTION_NAME, valueName + " must be an unsigned 32-bit integer");
    }
    return static_cast<uint32_t>(*integer);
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

  // Reads an enum value of the decompressed form: a name as for parseEnum, or the number of a value (see enumToJson).
  template <typename Enum, typename ParseFunction>
  Enum enumFromJson(const Json& value, const std::string& prefix, ParseFunction parse, const std::string& valueName) {
    if (value.is_string()) {
      return parseEnum<Enum>(value.get<std::string>(), prefix, parse);
    }
    const auto number = toInt64(value, valueName);
    if (number < std::numeric_limits<int32_t>::min() || number > std::numeric_limits<int32_t>::max()) {
      throw WrongValueException(CONVERT_FROM_JSON_FUNCTION_NAME, valueName + " must be a name or a 32-bit integer");
    }
    // protobuf enums are open: every int32 is a value of the enum type
    return static_cast<Enum>(number);
  }

  /*
   * Returns a description of a failed protobuf JSON read for an exception message, e.g. " (field device.id has a wrong type)".
   *
   * The message of the status is not used as it is, since it quotes the value it could not read (e.g. a device id or the
   * text of a wrong timezone offset), and exception messages end up in logs. Only the path of the field is taken from it,
   * which consists of names of the proto file; anything else gives an empty description.
   */
  std::string describeFailedRead(const google::protobuf::util::Status& status) {
    const std::string message(status.message());
    if (message.size() < 3 || message[0] != '(') {
      return "";
    }
    const auto end = message.find(')');
    if (end == std::string::npos || end == 1 || end > 200) {
      return "";
    }
    const auto fieldPath = message.substr(1, end - 1);
    const bool isFieldPath = std::all_of(fieldPath.begin(), fieldPath.end(), [](const char character) {
      return (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z') || (character >= '0' && character <= '9') || character == '_' || character == '.' || character == '[' ||
             character == ']';
    });
    return isFieldPath ? " (field " + fieldPath + " has a wrong type or value)" : "";
  }

  // Reads protobuf JSON into messagePb. Unknown fields are ignored, so that JSON of a newer version of the format can be read.
  auto parseProtobufJson(const std::string& json, google::protobuf::Message* messagePb) {
    google::protobuf::util::JsonParseOptions options;
    options.ignore_unknown_fields = true;
    return google::protobuf::util::JsonStringToMessage(json, messagePb, options);
  }

  /*
   * Returns a copy of a JSON object that only holds the members that are fields of the given protobuf message (under their
   * JSON name or their name in the proto file), with the objects of sub-messages reduced in the same way.
   *
   * The copy is never nested deeper than the message itself, however deeply the JSON is nested. Writing it as text, which
   * is done recursively, is therefore safe for JSON of any origin; writing the original could exhaust the stack.
   * Everything left out would be ignored by the protobuf JSON reader anyway (unknown fields). An object or array at a
   * place where the message has none is replaced by an empty one, so that the reader still reports the wrong type.
   * The message must not hold repeated fields or itself as sub-message, which is the case for the metadata.
   */
  Json reducedToMessageFields(const Json& object, const google::protobuf::Descriptor& descriptor) {
    Json reduced = Json::object();
    for (int i = 0; i < descriptor.field_count(); i++) {
      const auto* field = descriptor.field(i);
      for (const auto* name : {&field->json_name(), &field->name()}) {
        const auto member = object.find(*name);
        if (member == object.end()) {
          continue;
        }
        if (member->is_object() && field->message_type() != nullptr) {
          reduced[*name] = reducedToMessageFields(*member, *field->message_type());
        } else if (member->is_object()) {
          reduced[*name] = Json::object();
        } else if (member->is_array()) {
          reduced[*name] = Json::array();
        } else {
          reduced[*name] = *member;
        }
      }
    }
    return reduced;
  }

  // The metadata of decompressed JSON has the structure of the protobuf JSON format, so it is read by the protobuf JSON reader.
  std::optional<Metadata> parseMetadata(const Json& json) {
    if (!json.contains("metadata")) {
      return std::nullopt;
    }
    if (!json["metadata"].is_object()) {
      throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "Metadata must be an object");
    }
    MetadataPb metadataPb;
    const auto status = parseProtobufJson(reducedToMessageFields(json["metadata"], *MetadataPb::descriptor()).dump(), &metadataPb);
    if (!status.ok()) {
      throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "Metadata is malformed" + describeFailedRead(status));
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
      values.reserve(json["values"].size());
      for (const auto& value : json["values"]) {
        values.push_back(toInt64(value, "Values of an intValuesContainer"));
      }
      sensor.values = std::move(values);
    } else if (valuesType == DOUBLE_VALUES_CONTAINER) {
      sensor.values = json["values"].get<DoubleValues>();
    } else {
      throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "valuesType must be " + INT_VALUES_CONTAINER + " or " + DOUBLE_VALUES_CONTAINER);
    }

    const auto readChannel = [](const Json& typeJson) { return typeJson.contains("channel") ? toUint32(typeJson["channel"], "Sensor channel") : Channel{0}; };
    if (json.contains("accelerometer")) {
      const auto& accelerometerJson = json["accelerometer"];
      const auto type = accelerometerJson.contains("type") ? enumFromJson<AccelerometerType>(accelerometerJson["type"], ACCELEROMETER_TYPE_PREFIX, AccelerometerPb::Type_Parse, "Accelerometer type")
                                                           : AccelerometerPb::TYPE_UNSPECIFIED;
      sensor.type = Accelerometer{type, readChannel(accelerometerJson)};
    } else if (json.contains("electrocardiogram")) {
      sensor.type = Electrocardiogram{readChannel(json["electrocardiogram"])};
    } else if (json.contains("photoplethysmograph")) {
      const auto& photoplethysmographJson = json["photoplethysmograph"];
      Photoplethysmograph photoplethysmograph;
      if (photoplethysmographJson.contains("color")) {
        photoplethysmograph.light = enumFromJson<Color>(photoplethysmographJson["color"], COLOR_PREFIX, PhotoplethysmographPb::Color_Parse, "Photoplethysmograph color");
      } else if (photoplethysmographJson.contains("wavelengthNm")) {
        photoplethysmograph.light = toUint32(photoplethysmographJson["wavelengthNm"], "Photoplethysmograph wavelength");
      }
      photoplethysmograph.channel = readChannel(photoplethysmographJson);
      sensor.type = photoplethysmograph;
    }
    return sensor;
  }

  /*
   * Returns whether json holds the compressed form, i.e. is an object with the timestamps container as one of its keys.
   * Compressed JSON is read by the protobuf JSON reader, so it is not stored a second time here.
   * Throws Json::parse_error if the string is not valid JSON.
   */
  bool isCompressed(const std::string& json) {
    // Decompressed JSON does not name the timestamps container at all, which a text search shows without reading the JSON.
    if (json.find(COMPRESSED_TIMESTAMPS_CONTAINER) == std::string::npos && json.find(COMPRESSED_TIMESTAMPS_CONTAINER_PROTO_NAME) == std::string::npos) {
      return false;
    }
    // The name occurs somewhere: read the JSON once, look only at the keys of the top-level object and store nothing below it.
    bool hasTimestampsContainerKey = false;
    const Json::parser_callback_t readTopLevelKeys = [&hasTimestampsContainerKey](const int depth, const Json::parse_event_t event, Json& parsed) {
      if (depth == 0) {
        return true;  // the top-level value itself
      }
      if (depth == 1 && event == Json::parse_event_t::key && (parsed == COMPRESSED_TIMESTAMPS_CONTAINER || parsed == COMPRESSED_TIMESTAMPS_CONTAINER_PROTO_NAME)) {
        hasTimestampsContainerKey = true;
      }
      return false;
    };
    return Json::parse(json, readTopLevelKeys).is_object() && hasTimestampsContainerKey;
  }
}  // namespace

std::string Converter::convertToJson(const DataPb& dataPb, const DataForm dataForm, const int indent) {
  switch (dataForm) {
    case DataForm::Compressed: {
      // showing compressed data as JSON is not writing it (JSON is no exchange format), so every data that may be read is shown
      Inspector::validateCompressed(dataPb);
      std::string json;
      const auto status = google::protobuf::util::MessageToJsonString(dataPb, &json);
      if (!status.ok()) {
        // unreachable: every message can be written as protobuf JSON
        throw InvalidDataException(CONVERT_TO_JSON_FUNCTION_NAME, "The data cannot be written as JSON");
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
  throw InvalidDataException(CONVERT_TO_JSON_FUNCTION_NAME, "Unknown data form");
}

DataPb Converter::convertFromJson(const std::string& json, const ConvertFromJsonOptions& options) {
  if (options.maxSizeInBytes.has_value() && json.size() > *options.maxSizeInBytes) {
    throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "The JSON is larger than the maximum of " + std::to_string(*options.maxSizeInBytes) + " bytes given in the options");
  }
  bool isCompressedForm = false;
  Json parsedJson;  // only filled for the decompressed form
  try {
    isCompressedForm = isCompressed(json);
    if (!isCompressedForm) {
      parsedJson = Json::parse(json);
    }
  } catch (const Json::out_of_range&) {
    // C++-specific: a number like 1e999 is valid JSON, but nlohmann/json does not read a number that does not fit into a
    // double. So it is a value out of range wherever it stands, also in an unknown field.
    throw WrongValueException(CONVERT_FROM_JSON_FUNCTION_NAME, "Numbers must fit into a 64-bit floating-point number");
  } catch (const Json::exception&) {
    // a parse error; the base class is caught, so that no exception of nlohmann/json can leave this function
    throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "The string is not valid JSON");
  }

  if (isCompressedForm) {
    DataPb dataPb;
    // C++-specific: a 64-bit integer that does not fit into its protobuf type is a parse error of the protobuf JSON reader
    // (InvalidDataException), where pcore_ts, which checks the safe-integer range itself, throws a WrongValueException
    const auto status = parseProtobufJson(json, &dataPb);
    if (!status.ok()) {
      throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "The JSON is not compressed pcore data in the protobuf JSON format" + describeFailedRead(status));
    }
    Inspector::validateCompressed(dataPb);
    return dataPb;
  }

  if (!parsedJson.is_object()) {
    throw InvalidDataException(CONVERT_FROM_JSON_FUNCTION_NAME, "The JSON must be an object");
  }
  checkDecompressedJsonShape(parsedJson);
  Data data;
  data.metadata = parseMetadata(parsedJson);
  data.timestamps.reserve(parsedJson["timestamps"].size());
  for (const auto& timestamp : parsedJson["timestamps"]) {
    data.timestamps.push_back(toInt64(timestamp, "Unix timestamps"));
  }
  data.sensors.reserve(parsedJson["sensors"].size());
  for (const auto& sensor : parsedJson["sensors"]) {
    data.sensors.push_back(sensorFromJson(sensor));
  }
  return DataCompressor::compress(data);  // validation is done in the compress method
}
