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

#ifndef PCORE_CPP_METADATACOMPRESSOR_H
#define PCORE_CPP_METADATACOMPRESSOR_H

#include <optional>
#include "ProtobufDefinitions.h"
#include "models/Metadata.h"

namespace PCore {
  /**
   * @class MetadataCompressor
   * @brief Writes Metadata into its protobuf message and stamps it with the implemented pcore version and its minimum reader version.
   */
  class MetadataCompressor {
   public:
    /**
     * @brief Writes metadata into metadataPb.
     *
     * The pcore version is always set to PcoreVersion, the version of the specification that this library implements, and
     * the minimum reader version to PcoreMinReaderVersion, even if no metadata is given and whatever the metadata holds there.
     * The device is only written if it is set.
     * The timezone offset is not validated here but by Inspector::validateDecompressed.
     *
     * @param metadataPb The protobuf message to write into; it is cleared first.
     * @param metadata The optional metadata.
     */
    static void compress(MetadataPb* metadataPb, const std::optional<Metadata>& metadata);
  };
}  // namespace PCore

#endif  // PCORE_CPP_METADATACOMPRESSOR_H
