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


# 3.24 is needed for FetchContent: since that version the files of a downloaded archive get the time of their extraction
# (policy CMP0135), so that a changed archive is rebuilt reliably.
CMAKE_MINIMUM_REQUIRED(VERSION 3.24)

# Version of this library (not of the pcore specification, see .pcore-version).
# The values can be overwritten on the command line.
SET(PCORE_CPP_VERSION_MAJOR "2" CACHE STRING "pcore_cpp major version")
SET(PCORE_CPP_VERSION_MINOR "1" CACHE STRING "pcore_cpp minor version")
SET(PCORE_CPP_VERSION_PATCH "0" CACHE STRING "pcore_cpp patch version")
STRING(CONCAT PCORE_CPP_VERSION "${PCORE_CPP_VERSION_MAJOR}.${PCORE_CPP_VERSION_MINOR}.${PCORE_CPP_VERSION_PATCH}")

PROJECT(pcore_cpp VERSION "${PCORE_CPP_VERSION}" LANGUAGES CXX)

SET(CMAKE_CXX_STANDARD 17)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)

# Without a build type, CMake compiles without any optimization. A build of its own therefore defaults to Release; a
# project that includes this one decides itself. Debug or RelWithDebInfo (both with debug information) can be chosen with
# -DCMAKE_BUILD_TYPE=...; the type is passed on to the build of protobuf.
IF(PROJECT_IS_TOP_LEVEL AND NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    SET(CMAKE_BUILD_TYPE Release CACHE STRING "Build type: Release, Debug, RelWithDebInfo or MinSizeRel" FORCE)
ENDIF()
MESSAGE(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

#[[
  Use in another project

  The project can be built on its own or as a part of another project (ADD_SUBDIRECTORY or FetchContent). As a part of
  another project it only builds the library pcore_extern, unless that project switches the tests or examples on.
  Nothing here changes settings of the other project: the compile options below are only given to the targets of this
  project, and everything is written into PROJECT_BINARY_DIR.
]]
OPTION(PCORE_BUILD_TESTS "Build and register the tests of pcore_cpp" ${PROJECT_IS_TOP_LEVEL})
OPTION(PCORE_BUILD_EXAMPLES "Build the examples of pcore_cpp" ${PROJECT_IS_TOP_LEVEL})
SET(PCORE_COMPILE_OPTIONS -Wall)

INCLUDE(FetchContent)

#[[
  pcore specification

  The tag of github.com/preventicus/pcore that this library implements is named in .pcore-version.
  The proto file is compiled from that tag, and the spec test cases (unittest/**/*.json) are read from it.
]]
# a changed .pcore-version makes the next build configure again
SET_PROPERTY(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/.pcore-version)
FILE(STRINGS ${PROJECT_SOURCE_DIR}/.pcore-version PCORE_SPEC_TAG LIMIT_COUNT 1)
STRING(STRIP "${PCORE_SPEC_TAG}" PCORE_SPEC_TAG)
IF(NOT PCORE_SPEC_TAG MATCHES "^v([0-9]+)\\.([0-9]+)\\.([0-9]+)$")
    MESSAGE(FATAL_ERROR ".pcore-version must contain a tag of the form vMAJOR.MINOR.PATCH, but contains '${PCORE_SPEC_TAG}'")
ENDIF()
SET(PCORE_SPEC_VERSION_MAJOR ${CMAKE_MATCH_1})
SET(PCORE_SPEC_VERSION_MINOR ${CMAKE_MATCH_2})
SET(PCORE_SPEC_VERSION_PATCH ${CMAKE_MATCH_3})
MESSAGE(STATUS "pcore specification: ${PCORE_SPEC_TAG}")

#[[
  Minimum reader version: the oldest version of the specification whose implementations read the data that this library writes
  (metadata.min_reader_version). It is not part of the tag, but fixed for every version of the specification in the table
  "Minimum reader version" of its README. A new minor or major version of the specification must be looked up there.
]]
SET(PCORE_MIN_READER_VERSION_OF_SPEC "2.3")
SET(PCORE_MIN_READER_VERSION_MAJOR 2)
SET(PCORE_MIN_READER_VERSION_MINOR 1)
SET(PCORE_MIN_READER_VERSION_PATCH 0)
IF(NOT "${PCORE_SPEC_VERSION_MAJOR}.${PCORE_SPEC_VERSION_MINOR}" STREQUAL PCORE_MIN_READER_VERSION_OF_SPEC)
    MESSAGE(FATAL_ERROR "The minimum reader version in CMakeLists.txt belongs to version ${PCORE_MIN_READER_VERSION_OF_SPEC} of the specification, "
            "but .pcore-version names ${PCORE_SPEC_TAG}: take the minimum reader version of this version from the README of the specification")
ENDIF()

FETCHCONTENT_DECLARE(
        pcore
        GIT_REPOSITORY https://github.com/preventicus/pcore.git
        GIT_TAG        ${PCORE_SPEC_TAG}
        GIT_SHALLOW    TRUE
)
FETCHCONTENT_MAKEAVAILABLE(pcore)

#[[
  Protobuf

  Built from the submodule external/google-protobuf into the build directory when configuring.
  The script builds it again when the commit of the submodule or the build type has changed.
]]
SET(PROTOBUF_ROOT ${PROJECT_BINARY_DIR}/google/protobuf)
SET(PROTOBUF_ROOT_BUILD ${PROJECT_BINARY_DIR}/google/protobuf_build)
# protobuf is built with the same cmake, compiler, toolchain and SDK as this project, so that the libraries fit together
SET(ENV{CMAKE_EXECUTABLE} ${CMAKE_COMMAND})
SET(ENV{CXX} ${CMAKE_CXX_COMPILER})
IF(CMAKE_TOOLCHAIN_FILE)
    SET(ENV{CMAKE_TOOLCHAIN_FILE} ${CMAKE_TOOLCHAIN_FILE})
ENDIF()
IF(CMAKE_OSX_SYSROOT)
    SET(ENV{SDKROOT} ${CMAKE_OSX_SYSROOT})
ENDIF()
EXECUTE_PROCESS(
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/scripts/
    COMMAND ./install_protobuf.sh ${PROJECT_SOURCE_DIR}/external/google-protobuf ${PROTOBUF_ROOT} ${PROTOBUF_ROOT_BUILD} "${CMAKE_BUILD_TYPE}"
    RESULT_VARIABLE INSTALL_PROTOBUF_RESULT
    OUTPUT_VARIABLE INSTALL_PROTOBUF_OUTPUT
    ERROR_VARIABLE INSTALL_PROTOBUF_ERROR
)
IF(NOT INSTALL_PROTOBUF_RESULT EQUAL 0)
    MESSAGE(FATAL_ERROR "install_protobuf.sh failed (exit code ${INSTALL_PROTOBUF_RESULT}).\n--- error output:\n${INSTALL_PROTOBUF_ERROR}\n--- output:\n${INSTALL_PROTOBUF_OUTPUT}")
ENDIF()

FIND_PACKAGE(Protobuf CONFIG REQUIRED PATHS ${PROTOBUF_ROOT} NO_DEFAULT_PATH)
MESSAGE(STATUS "Protobuf version: ${Protobuf_VERSION}")
SET(PROTOC_EXECUTABLE ${PROTOBUF_ROOT}/bin/protoc)

#[[
  Generated code

  pcore.pb.h/.cc and PcoreVersion.h are generated into the build directory, never into the source tree.
  protoc writes into a directory of its own, and the files are only copied when their content has changed: protoc gives
  its files a new time stamp on every run, and since nearly every source includes pcore.pb.h, every configure would
  otherwise rebuild everything.
]]
SET(PCORE_GENERATED_DIR ${PROJECT_BINARY_DIR}/generated/pcore)
SET(PCORE_PROTOC_OUTPUT_DIR ${PROJECT_BINARY_DIR}/generated/protoc-output)
FILE(MAKE_DIRECTORY ${PCORE_GENERATED_DIR} ${PCORE_PROTOC_OUTPUT_DIR})
SET(PCORE_PROTO_DIR ${pcore_SOURCE_DIR}/protobuf_definitions)
EXECUTE_PROCESS(
        COMMAND ${PROTOC_EXECUTABLE} --proto_path=${PCORE_PROTO_DIR} --cpp_out=${PCORE_PROTOC_OUTPUT_DIR} ${PCORE_PROTO_DIR}/pcore.proto
        RESULT_VARIABLE PROTOC_RESULT
        ERROR_VARIABLE PROTOC_ERROR
)
IF(NOT PROTOC_RESULT EQUAL 0)
    MESSAGE(FATAL_ERROR "protoc failed with error: ${PROTOC_ERROR}")
ENDIF()
FOREACH(GENERATED_FILE pcore.pb.h pcore.pb.cc)
    FILE(COPY_FILE ${PCORE_PROTOC_OUTPUT_DIR}/${GENERATED_FILE} ${PCORE_GENERATED_DIR}/${GENERATED_FILE} ONLY_IF_DIFFERENT)
ENDFOREACH()
CONFIGURE_FILE(configure/PcoreVersion.h.in ${PCORE_GENERATED_DIR}/PcoreVersion.h @ONLY)

#[[
  JSON library, used by the Converter and by the spec tests
]]
FETCHCONTENT_DECLARE(
        nlohmann_json
        URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
        URL_HASH SHA256=d6c65aca6b1ed68e7a182f4757257b107ae403032760ed6ef121c9d55e81757d
)
FETCHCONTENT_MAKEAVAILABLE(nlohmann_json)

ADD_SUBDIRECTORY(src)

IF(PCORE_BUILD_TESTS)
    ENABLE_TESTING()
    ADD_SUBDIRECTORY(test)
ENDIF()
IF(PCORE_BUILD_EXAMPLES)
    ADD_SUBDIRECTORY(examples)
ENDIF()
