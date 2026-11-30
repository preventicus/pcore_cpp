#[[
Created by Jakob Glueck 2023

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
]]


FILE(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/src/*.cpp)
FILE(GLOB_RECURSE HEADER_FILES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/include/*.h)
SET(PROTO_FILES ${PCORE_GENERATED_DIR}/pcore.pb.cc ${PCORE_GENERATED_DIR}/pcore.pb.h ${PCORE_GENERATED_DIR}/PcoreVersion.h)

ADD_LIBRARY(libpcore_extern STATIC ${SRC_FILES} ${HEADER_FILES} ${PROTO_FILES})
TARGET_INCLUDE_DIRECTORIES(libpcore_extern PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${PCORE_GENERATED_DIR}>
)
TARGET_LINK_LIBRARIES(libpcore_extern
    PUBLIC protobuf::libprotobuf
    PRIVATE nlohmann_json::nlohmann_json
)
SET_TARGET_PROPERTIES(libpcore_extern PROPERTIES
    OUTPUT_NAME pcore_extern
    VERSION ${PCORE_VERSION}
    SOVERSION ${PCORE_MAJOR_VERSION}
)

INSTALL(TARGETS libpcore_extern
    RUNTIME DESTINATION pcore/bin
    LIBRARY DESTINATION pcore/lib
    ARCHIVE DESTINATION pcore/lib
)
INSTALL(DIRECTORY ${PROJECT_SOURCE_DIR}/include/ DESTINATION pcore/include FILES_MATCHING PATTERN "*.h")
INSTALL(FILES ${PCORE_GENERATED_DIR}/pcore.pb.h ${PCORE_GENERATED_DIR}/PcoreVersion.h DESTINATION pcore/include)
