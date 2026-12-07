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

#ifndef PCORE_CPP_TESTDATA_H
#define PCORE_CPP_TESTDATA_H

#include <cstdint>
#include <optional>
#include <vector>
#include "ProtobufDefinitions.h"
#include "models/Data.h"
#include "models/Version.h"

namespace TestData {
  /*
   * The decompressed example data shared by several tests (as buildNormalData in pcore_ts): complete metadata,
   * three timestamps and one sensor of every kind (an electrocardiogram, a photoplethysmograph with a color,
   * one with a wavelength and double values, and an accelerometer).
   */
  PCore::Data buildNormalData();

  // Compressed data that only holds the given timestamps container and no sensor (not valid, for the Inspector getters)
  PCore::DataPb buildTimestampsDataPb(uint64_t firstUnixTimestampInMs,
                                      const std::vector<uint32_t>& sectionsSizes,
                                      const std::vector<uint32_t>& innerSectionsDurationsInMs,
                                      const std::vector<uint32_t>& outerSectionsDurationsInMs);

  // Compressed data with the given timestamps container and an ECG sensor (channel 1) with the given compressed int values
  PCore::DataPb buildDataPb(uint64_t firstUnixTimestampInMs,
                            const std::vector<uint32_t>& sectionsSizes,
                            const std::vector<uint32_t>& innerSectionsDurationsInMs,
                            const std::vector<uint32_t>& outerSectionsDurationsInMs,
                            const std::vector<int64_t>& compressedIntValues);

  // Compressed data with the timestamps [10, 20, 30] and an ECG sensor (channel 1) with the values [1, 2, 3]
  PCore::DataPb compressedEcgData();

  // compressedEcgData() with other versions in its metadata; std::nullopt clears a version
  PCore::DataPb compressedEcgDataWithVersions(const std::optional<PCore::Version>& pcoreVersion, const std::optional<PCore::Version>& minReaderVersion);

  // Expects that versionPb is the version of the pcore specification that this library implements
  void expectCurrentPcoreVersion(const PCore::VersionPb& versionPb);

  // Expects that versionPb is the minimum reader version of the version of the pcore specification that this library implements
  void expectCurrentMinReaderVersion(const PCore::VersionPb& versionPb);
}  // namespace TestData

#endif  // PCORE_CPP_TESTDATA_H
