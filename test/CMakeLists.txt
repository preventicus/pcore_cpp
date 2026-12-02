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


# The archive of the tag release-1.12.1 with its checksum: should the tag ever be moved, the build stops instead of
# silently testing with other code (as for nlohmann/json in the main CMakeLists.txt)
FETCHCONTENT_DECLARE(
    googletest
    URL      https://github.com/google/googletest/archive/refs/tags/release-1.12.1.tar.gz
    URL_HASH SHA256=81964fe578e9bd7c94dfdb09c8e4d6e6759e19967e397dbea48d1c10e45d0df2
)
# googletest is only needed to build the tests, it is not installed together with the library
SET(INSTALL_GTEST OFF)
FETCHCONTENT_MAKEAVAILABLE(googletest)
INCLUDE(GoogleTest)

SET(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/test/bin)

FILE(GLOB SPEC_TEST_SRC_FILES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/test/spec/*.cpp)

# Tests of this implementation: every source file below test/ except the spec test sources. They are removed by name and
# not with a pattern, since the path of the project may contain characters that have a meaning in a regular expression.
FILE(GLOB_RECURSE UNIT_TEST_SRC_FILES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/test/*.cpp)
LIST(REMOVE_ITEM UNIT_TEST_SRC_FILES ${SPEC_TEST_SRC_FILES})
ADD_EXECUTABLE(unitTest ${UNIT_TEST_SRC_FILES})
TARGET_INCLUDE_DIRECTORIES(unitTest PRIVATE ${PROJECT_SOURCE_DIR}/test)
TARGET_LINK_LIBRARIES(unitTest gtest_main pcore_extern nlohmann_json::nlohmann_json)
TARGET_COMPILE_OPTIONS(unitTest PRIVATE ${PCORE_COMPILE_OPTIONS})
GTEST_DISCOVER_TESTS(unitTest)

# Language-neutral test cases of the pcore specification, read from unittest/**/*.json of the tag in .pcore-version
ADD_EXECUTABLE(specTest ${SPEC_TEST_SRC_FILES})
TARGET_INCLUDE_DIRECTORIES(specTest PRIVATE ${PROJECT_SOURCE_DIR}/test)
TARGET_COMPILE_DEFINITIONS(specTest PRIVATE PCORE_SPEC_UNITTEST_DIR="${pcore_SOURCE_DIR}/unittest")
TARGET_LINK_LIBRARIES(specTest gtest_main pcore_extern nlohmann_json::nlohmann_json)
TARGET_COMPILE_OPTIONS(specTest PRIVATE ${PCORE_COMPILE_OPTIONS})
GTEST_DISCOVER_TESTS(specTest)
