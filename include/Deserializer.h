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

#ifndef PCORE_CPP_DESERIALIZER_H
#define PCORE_CPP_DESERIALIZER_H

#include "interfaces/Deserializable.h"

#include "models/Header.h"
#include "models/Sensors.h"
#include "models/UnixTimestamp.h"
#include "models/SectionIdxs.h"
namespace PCore {

class Deserializer final : public Deserializable {
 public:
  [[nodiscard]] Data deserialize(const DataPb& dataPb, DataForm dataForm) const final;

 private:
  [[nodiscard]] static Header deserialize(const HeaderPb& headerPb) noexcept;
  [[nodiscard]] static Version deserialize(const VersionPb& versionPb) noexcept;
  [[nodiscard]] static Body deserialize(const BodyPb& bodyPb, DataForm dataForm);
  [[nodiscard]] static Sensor deserialize(const SensorPb& sensorPb, DataForm dataForm);
  [[nodiscard]] static CompressedTimestamps deserializeToCompressedTimestamps(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept;
  [[nodiscard]] static CompressedTimestamps deserializeToCompressedTimestamps(const UnixTimestampsPb& unixTimestampsInMsPb) noexcept;
  [[nodiscard]] static unixTimestamps deserializeToUncompressedTimestamps(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept;
  [[nodiscard]] static Photoplethysmograph deserialize(const PhotoplethysmographPb& photoplethysmographPb, DataForm dataForm);
  [[nodiscard]] static Accelerometer deserialize(const AccelerometerPb& accelerometerPb, DataForm dataForm);
  [[nodiscard]] static uncompressedValues deserializeToUncompressedValues(const CompressedValuesPb& compressedValuesPb) noexcept;
  [[nodiscard]] static compressedValues deserializeToCompressedValues(const UncompressedValuesPb& uncompressedValuesPb);

  template <typename T, typename P, typename... Args>
  [[nodiscard]] static std::vector<T> protobufToVector(const P& valuesPb, const Args&... args);

  [[nodiscard]] static sectionIdxsPB findSectionIdxs(const UnixTimestampsPb& unixTimestampsInMsPb) noexcept;
};
}  // namespace PCore

#endif  // PCORE_CPP_DESERIALIZER_H
