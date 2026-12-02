# Created by Jakob Glueck 2023

# Copyright © 2023 PREVENTICUS GmbH

# Redistribution and use in source and binary forms, with or without modification,
# are permitted provided that the following conditions are met:

# 1. Redistributions of source code must retain the above copyright notice,
#    this list of conditions and the following disclaimer.

# 2. Redistributions in binary form must reproduce the above copyright notice,
#    this list of conditions and the following disclaimer in the documentation
#    and/or other materials provided with the distribution.

# 3. Neither the name of the copyright holder nor the names of its contributors
#    may be used to endorse or promote products derived from this software without
#    specific prior written permission.

# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
# ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
# WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
# DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
# ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
# (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
# LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
# ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
# (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
# SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

all: format unittest

SOURCE_DIRS = src include test examples
# another version of clang-format can format differently; the CI pins version 14 with make format CLANG_FORMAT=clang-format-14
CLANG_FORMAT ?= clang-format

format:
		find $(SOURCE_DIRS) -name "*.cpp" -o -name "*.h" | xargs $(CLANG_FORMAT) -i

unittest:
		mkdir -p build && cd build && cmake .. && make -j 8 && ctest --output-on-failure

build:
		mkdir -p build && cd build && cmake .. && make -j 8

# Builds and runs the tests with AddressSanitizer and UndefinedBehaviorSanitizer in a build directory of its own: every
# access outside of memory and every undefined behavior that a test triggers stops the test. Protobuf itself is not
# instrumented.
SANITIZE_FLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all
sanitize:
		mkdir -p build-sanitize && cd build-sanitize && cmake .. -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="$(SANITIZE_FLAGS)" -DCMAKE_EXE_LINKER_FLAGS="$(SANITIZE_FLAGS)" && make -j 8 && ctest --output-on-failure

doxygen:
		doxygen doxyConfig

.PHONY: all format unittest build sanitize doxygen
