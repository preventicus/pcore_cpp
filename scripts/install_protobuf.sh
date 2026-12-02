#!/bin/bash

# Created by Steve Merschel 2025
#
# Copyright © 2025 PREVENTICUS GmbH
#
# Redistribution and use in source and binary forms, with or without modification,
# are permitted provided that the following conditions are met:
#
# 1. Redistributions of source code must retain the above copyright notice,
#    this list of conditions and the following disclaimer.
#
# 2. Redistributions in binary form must reproduce the above copyright notice,
#    this list of conditions and the following disclaimer in the documentation
#    and/or other materials provided with the distribution.
#
# 3. Neither the name of the copyright holder nor the names of its contributors
#    may be used to endorse or promote products derived from this software without
#    specific prior written permission.
#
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

# Builds protobuf from its sources and installs it. Nothing is done if exactly this version is already installed.
#
# $1 protobuf source directory (the submodule external/google-protobuf)
# $2 protobuf install directory
# $3 protobuf build directory
# $4 build type, e.g. Release (optional)
#
# The environment variable CMAKE_EXECUTABLE names the cmake to use (optional, default: cmake). CXX, CMAKE_TOOLCHAIN_FILE and
# SDKROOT are taken by cmake from the environment as usual.
# The install and the build directory are owned by this script: they are removed before protobuf is built again.

# -e: stop at the first failing command, -u: an unset variable is an error, pipefail: a pipeline fails if one of its commands fails
set -euo pipefail

if [ "$#" -lt 3 ] || [ -z "$1" ] || [ -z "$2" ] || [ -z "$3" ]; then
    echo "usage: $0 <protobuf source directory> <install directory> <build directory> [build type]" >&2
    exit 2
fi

SOURCE_DIR=${1%/}
INSTALL_DIR=${2%/}
BUILD_DIR=${3%/}
BUILD_TYPE=${4:-}
CMAKE=${CMAKE_EXECUTABLE:-cmake}

if [ ! -f "$SOURCE_DIR/CMakeLists.txt" ]; then
    echo "No protobuf sources in $SOURCE_DIR. Run: git submodule update --init --recursive" >&2
    exit 1
fi

# The stamp names what is installed: the commit of the protobuf sources, the build type and the compiler. It is written as
# the very last step, so an interrupted build leaves no stamp, and a submodule update, another build type or another
# compiler makes it differ. In these cases protobuf is built again instead of silently keeping an old or unfitting one.
SOURCE_COMMIT=unknown
# --show-prefix is empty only at the top of a repository, i.e. if the sources are a git checkout of their own (the submodule)
if [ "$(git -C "$SOURCE_DIR" rev-parse --show-prefix 2>/dev/null || echo not-a-repository)" = "" ]; then
    SOURCE_COMMIT=$(git -C "$SOURCE_DIR" rev-parse HEAD)
fi
STAMP="protobuf commit: $SOURCE_COMMIT, build type: ${BUILD_TYPE:-none}, compiler: ${CXX:-default}"
STAMP_FILE="$INSTALL_DIR/.install_protobuf_stamp"

if [ -f "$STAMP_FILE" ] && [ "$(cat "$STAMP_FILE")" = "$STAMP" ]; then
    echo "protobuf is already installed in $INSTALL_DIR ($STAMP)"
    exit 0
fi

rm -rf "$INSTALL_DIR" "$BUILD_DIR"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

CMAKE_ARGUMENTS=(-DCMAKE_CXX_STANDARD=17 -Dprotobuf_BUILD_TESTS=OFF "-DCMAKE_INSTALL_PREFIX=$INSTALL_DIR")
if [ -n "$BUILD_TYPE" ]; then
    CMAKE_ARGUMENTS+=("-DCMAKE_BUILD_TYPE=$BUILD_TYPE")
fi
"$CMAKE" "${CMAKE_ARGUMENTS[@]}" "$SOURCE_DIR"
"$CMAKE" --build . --parallel "$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 8)"
"$CMAKE" --install .

# these two files are included by the generated code but are not installed by protobuf
cp "$SOURCE_DIR/src/google/protobuf/port_def.inc" "$INSTALL_DIR/include/google/protobuf"
cp "$SOURCE_DIR/src/google/protobuf/port_undef.inc" "$INSTALL_DIR/include/google/protobuf"

echo "$STAMP" > "$STAMP_FILE"
echo "protobuf is installed in $INSTALL_DIR ($STAMP)"
