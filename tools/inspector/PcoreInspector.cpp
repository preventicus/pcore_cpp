/*

Created by Steve Merschel 2025

Copyright © 2025 PREVENTICUS GmbH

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

#include "PcoreInspector.h"
#include "numeric"

UnixTimestamp PcoreInspector::getFirstUnixTimestamp(const PCore::DataPb& dataPb) noexcept {
  if (!dataPb.has_compressed_timestamps_container()) {
    return 0;
  }
  return dataPb.compressed_timestamps_container().first_unix_timestamp_ms();
}

UnixTimestamp PcoreInspector::getLastUnixTimestamp(const PCore::DataPb& dataPb) noexcept {
  if (!dataPb.has_compressed_timestamps_container()) {
    return 0;
  }
  const auto& compressedTimestampsContainer = dataPb.compressed_timestamps_container();
  UnixTimestamp lastUnixTimestamp = std::accumulate(compressedTimestampsContainer.outer_sections_durations_ms().begin(),
                                                    compressedTimestampsContainer.outer_sections_durations_ms().end(),
                                                    compressedTimestampsContainer.first_unix_timestamp_ms());
  const auto size = compressedTimestampsContainer.inner_sections_durations_ms_size();
  lastUnixTimestamp += compressedTimestampsContainer.inner_sections_durations_ms(size-1) * (compressedTimestampsContainer.sections_sizes(size-1) - 1);
  return lastUnixTimestamp;
}

size_t PcoreInspector::getNumberOfSections(const PCore::DataPb& dataPb) noexcept {
    if (!dataPb.has_compressed_timestamps_container()) {
      return 0;
    }
    return dataPb.compressed_timestamps_container().sections_sizes().size();
}

size_t PcoreInspector::getNumberOfElements(const PCore::DataPb& dataPb) noexcept {
  if (dataPb.sensors().empty()) {
    return 0;
  }
  if (dataPb.sensors(0).has_int_values_container()) {
    return dataPb.sensors(0).int_values_container().values().size();
  }
  if (dataPb.sensors(0).has_double_values_container()) {
    return dataPb.sensors(0).double_values_container().values().size();
  }
  return 0;
}
