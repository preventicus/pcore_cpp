#!/bin/bash
# $1 Protobuf-Main-Directory
# $2 Protobuf-Install_Directory
# $3 Protobuf-Build Directory

set +x

FILE=$2/include/google/protobuf/map.h
if test -f "$FILE"; then
    echo "$FILE exists."
    exit
fi

cd $1
mkdir -p $3
cd $3
$CMAKE_EXECUTALBE -DCMAKE_CXX_STANDARD=17 -Dprotobuf_BUILD_TESTS=OFF -DCMAKE_INSTALL_PREFIX=$2 $1
make -j8
make install

cp $1/src/google/protobuf/port_def.inc $2/include/google/protobuf
cp $1/src/google/protobuf/port_undef.inc $2/include/google/protobuf
