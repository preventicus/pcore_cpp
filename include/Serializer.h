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
  [[nodiscard]] DataPb serialize(sensors sensors, timezoneOffset timezoneOffsetInMin, DataForm dataForm) const final;
 private:
  static void serialize(HeaderPb* headerPb, timezoneOffset timezoneOffsetInMin);
  static void serialize(VersionPb* versionPb);
  static void serialize(BodyPb* bodyPb, const sensors& sensors, DataForm dataForm);
  static void serialize(SensorPb* sensorPb, const Sensor& sensor, DataForm dataForm);

  static void serialize(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const CompressedTimestamps& compressedTimestamps);
  static void serialize(UncompressedTimestampsContainerPb* uncompressedTimestampsContainerPb, const CompressedTimestamps& compressedTimestamps);

  static void serialize(UncompressedTimestampsContainerPb* uncompressedTimestampsContainerPb, const unixTimestamps& unixTimestamps);
  static void serialize(CompressedTimestampsContainerPb* compressedTimestampsContainerPb, const unixTimestamps& unixTimestamps);

  static void serialize(PhotoplethysmographContainerPb* photoplethysmographContainerPb, const photoplethysmographs& photoplethysmographs, DataForm dataForm);
  static void serialize(AccelerometerContainerPb* accelerometerContainerPb, const accelerometers& accelerometers, DataForm dataForm);

  static void serialize(PhotoplethysmographPb* photoplethysmographPb, const Photoplethysmograph& photoplethysmograph, DataForm dataForm);
  static void serialize(AccelerometerPb* accelerometerPb, const Accelerometer& accelerometer, DataForm dataForm);

  static void serialize(UncompressedValuesContainerPb* uncompressedValuesContainerPb, const uncompressedValues& uncompressedValues);
  static void serialize(CompressedValuesContainerPb* compressedValuesContainerPb, const compressedValues& compressedValues);

  static void serializeToCompressedValues(CompressedValuesContainerPb* compressedValuesContainerPb, const uncompressedValues& uncompressedValues);
  static void serializeToUncompressedValues(UncompressedValuesContainerPb* uncompressedValuesContainerPb, const compressedValues& compressedValues);

  [[nodiscard]] static sectionIdxs findSectionIdxs(const unixTimestamps& unixTimestampsInMs) noexcept;
};
}  // namespace PCore
#endif  // PCORE_CPP_SERIALIZER_H
