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

#ifndef PCORE_CPP_SERIALIZER_H
#define PCORE_CPP_SERIALIZER_H

#include "interfaces/Serializable.h"

#include "models/Data.h"
#include "models/SectionIdxs.h"
#include "models/UncompressedValues.h"

namespace PCore {
class Serializer final : public Serializable {
 public:
  /**
   * @brief Serializes the data from given sensors into a specific data format, considering the timezone offset.
   *
   * This function serializes the data from the provided sensors into a specific data format, taking into account
   * the given timezone offset in minutes. The serialized data can be obtained by passing the desired data format.
   *
   * @param sensors The sensors object which contains the data to be serialized.
   * @param timezoneOffsetInMin The timezone offset in minutes to be considered during serialization.
   * @param dataForm The data format to be used for serialization.
   * @return The serialized data in the specified data format.
   */
  [[nodiscard]] DataPb serialize(sensors sensors, timezoneOffset timezoneOffsetInMin, DataForm dataForm) const final;

 private:
  /**
   * @brief Serialize to the headerPb pointer with given timezone offset.
   *
   * This function serializes the object into headerPb.
   *
   * @param headerPb The pointer to be serialised in.
   * @param timezoneOffsetInMin The timezone offset in minutes.
   */
  static void serialize(HeaderPb* headerPb, timezoneOffset timezoneOffsetInMin);

  /**
   * @brief Serialize to the versionPb pointer.
   *
   * This function serializes the object into versionPb.
   * The Version is set automatically.
   *
   * @param versionPb The pointer to be serialised in.
   */
  static void serialize(VersionPb* versionPb);

  /**
   * @brief Serialize to the bodyPb pointer.
   *
   * This function serializes the given sensors into bodyPb in the given dataForm.
   *
   * @param bodyPb The pointer to be serialised in.
   * @param sensors The list of sensors to be serialized.
   * @param dataForm The desired data form.
   */
  static void serialize(BodyPb* bodyPb, const sensors& sensors, DataForm dataForm);

  /**
   * @brief Serialize to the sensorPb pointer.
   *
   * This function serializes the given sensor into sensorPb in the given dataForm.
   *
   * @param sensorPb The pointer to be serialised in.
   * @param sensor The sensor to be serialized.
   * @param dataForm The desired data form.
   */
  static void serialize(SensorPb* sensorPb, const Sensor& sensor, DataForm dataForm);

  /**
   * @brief Serialize to the compressedTimestampsContainerPb pointer.
   *
   * This function serializes the given compressedTimestamps into compressedTimestampsContainerPb.
   *
   * @param compressedTimestampsContainerPb The pointer to be serialised in.
   * @param compressedTimestamps The compressedTimestamps to be serialized.
   */
  static void serialize(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const CompressedTimestamps& compressedTimestamps);

  /**
   * @brief Serialize to the uncompressedTimestampsContainerPb pointer.
   *
   * This function serializes the given compressedTimestamps into uncompressedTimestampsContainerPb.
   *
   * @param uncompressedTimestampsContainerPb The pointer to be serialised in.
   * @param compressedTimestamps The compressedTimestamps to be serialized.
   */
  static void serialize(UncompressedTimestampsContainerPb* uncompressedTimestampsContainerPb, const CompressedTimestamps& compressedTimestamps);

  /**
   * @brief Serialize to the uncompressedTimestampsContainerPb pointer.
   *
   * This function serializes the given unixTimestamps into uncompressedTimestampsContainerPb.
   *
   * @param uncompressedTimestampsContainerPb The pointer to be serialised in.
   * @param unixTimestamps The unixTimestamps to be serialized.
   */
  static void serialize(UncompressedTimestampsContainerPb* uncompressedTimestampsContainerPb, const unixTimestamps& unixTimestamps);

  /**
   * @brief Serialize to the compressedTimestampsContainerPb pointer.
   *
   * This function serializes the given unixTimestamps into compressedTimestampsContainerPb.
   *
   * @param compressedTimestampsContainerPb The pointer to be serialised in.
   * @param unixTimestamps The unixTimestamps to be serialized.
   */
  static void serialize(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const unixTimestamps& unixTimestamps);

  /**
   * @brief Serialize to the photoplethysmographContainerPb pointer.
   *
   * This function serializes the given photoplethysmographs into photoplethysmographContainerPb in the given data form .
   *
   * @param photoplethysmographContainerPb The pointer to be serialised in.
   * @param photoplethysmographs The photoplethysmographs to be serialized.
   * @param dataForm The desired data form.
   */
  static void serialize(PhotoplethysmographContainerPb* photoplethysmographContainerPb,
                        const photoplethysmographs& photoplethysmographs,
                        DataForm dataForm);

  /**
   * @brief Serialize to the accelerometerContainerPb pointer.
   *
   * This function serializes the given accelerometers into accelerometerContainerPb in the given data form .
   *
   * @param accelerometerContainerPb The pointer to be serialised in.
   * @param accelerometers The accelerometers to be serialized.
   * @param dataForm The desired data form.
   */
  static void serialize(AccelerometerContainerPb* accelerometerContainerPb, const accelerometers& accelerometers, DataForm dataForm);

  /**
   * @brief Serialize to the photoplethysmographPb pointer.
   *
   * This function serializes the given photoplethysmograph into photoplethysmographPb in the given data form .
   *
   * @param photoplethysmographPb The pointer to be serialised in.
   * @param photoplethysmograph The photoplethysmograph to be serialized.
   * @param dataForm The desired data form.
   */
  static void serialize(PhotoplethysmographPb* photoplethysmographPb, const Photoplethysmograph& photoplethysmograph, DataForm dataForm);

  /**
   * @brief Serialize to the accelerometerPb pointer.
   *
   * This function serializes the given accelerometers into accelerometerPb in the given data form .
   *
   * @param accelerometerPb The pointer to be serialised in.
   * @param accelerometers The accelerometers to be serialized.
   * @param dataForm The desired data form.
   */
  static void serialize(AccelerometerPb* accelerometerPb, const Accelerometer& accelerometer, DataForm dataForm);

  /**
   * @brief Serialize to the uncompressedValuesContainerPb pointer.
   *
   * This function serializes the given uncompressedValues into uncompressedValuesContainerPb.
   *
   * @param uncompressedValuesContainerPb The pointer to be serialised in.
   * @param uncompressedValues The uncompressedValues to be serialized.
   */
  static void serialize(UncompressedValuesContainerPb* uncompressedValuesContainerPb, const uncompressedValues& uncompressedValues);

  /**
   * @brief Serialize to the compressedValuesContainerPb pointer.
   *
   * This function serializes the given compressedValues into compressedValuesContainerPb.
   *
   * @param compressedValuesContainerPb The pointer to be serialised in.
   * @param compressedValues The compressedValues to be serialized.
   */
  static void serialize(CompressedValuesContainerPb* compressedValuesContainerPb, const compressedValues& compressedValues);

  /**
   * @brief Serialize to the compressedValuesContainerPb pointer.
   *
   * This function serializes the given uncompressedValues into compressedValuesContainerPb.
   *
   * @param compressedValuesContainerPb The pointer to be serialised in.
   * @param uncompressedValues The uncompressedValues to be serialized.
   */
  static void serializeToCompressedValues(CompressedValuesContainerPb* compressedValuesContainerPb, const uncompressedValues& uncompressedValues);

  /**
   * @brief Serialize to the uncompressedValuesContainerPb pointer.
   *
   * This function serializes the given compressedValues into uncompressedValuesContainerPb.
   *
   * @param uncompressedValuesContainerPb The pointer to be serialised in.
   * @param compressedValues The compressedValues to be serialized.
   */
  static void serializeToUncompressedValues(UncompressedValuesContainerPb* uncompressedValuesContainerPb, const compressedValues& compressedValues);

  /**
   * @brief Finds the section indexes in the given unixTimestampsInMs object.
   *
   * This function finds the section indexes in the given unixTimestampsInMs object and returns them as a sectionIdxs object.
   *
   * @param unixTimestampsInMs The unixTimestampsInMs object to find section indexes for.
   * @return A sectionIdxs object containing the section indexes.
   */
  [[nodiscard]] static sectionIdxs findSectionIdxs(const unixTimestamps& unixTimestampsInMs) noexcept;
};
}  // namespace PCore
#endif  // PCORE_CPP_SERIALIZER_H
