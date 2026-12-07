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

#include <gtest/gtest.h>
#include <limits>
#include <utility>
#include "Exceptions.h"
#include "PcoreVersion.h"
#include "builder/MetadataBuilder.h"
#include "compressor/MetadataCompressor.h"
#include "decompressor/DataDecompressor.h"
#include "decompressor/SensorDecompressor.h"
#include "helpers/TestData.h"

using namespace PCore;

/*
 * Tests without counterpart in the spec test cases (unittest/ of the pcore specification), which are run by specTest.
 */

namespace {
  DataPb dataPbWithDoubleValues(const std::vector<double>& values) {
    auto dataPb = TestData::buildDataPb(1, {3}, {1}, {0}, {});
    auto* sensorPb = dataPb.mutable_sensors(0);
    sensorPb->mutable_double_values_container()->mutable_values()->Add(values.begin(), values.end());
    return dataPb;
  }
}  // namespace

TEST(DataDecompressorTest, NonFiniteDoubleValueTest) {
  // not covered by the spec test cases, because JSON cannot represent NaN and Infinity
  EXPECT_THROW((void)DataDecompressor::decompress(dataPbWithDoubleValues({1, std::numeric_limits<double>::quiet_NaN(), 3})), WrongValueException);
  EXPECT_THROW((void)DataDecompressor::decompress(dataPbWithDoubleValues({1, std::numeric_limits<double>::infinity(), 3})), WrongValueException);
  EXPECT_THROW((void)DataDecompressor::decompress(dataPbWithDoubleValues({1, -std::numeric_limits<double>::infinity(), 3})), WrongValueException);
  EXPECT_NO_THROW((void)DataDecompressor::decompress(dataPbWithDoubleValues({1, 2, 3})));
}

TEST(DataDecompressorTest, MetaDataTest) {
  // the metadata is carried over unchanged
  auto dataPb = TestData::buildDataPb(1, {1}, {0}, {0}, {5});
  const auto metadata = MetadataBuilder().withTimezoneOffset(400).withDeviceId("123").withDeviceName("ABC").withDeviceManufacturer("XYZ").withDeviceFirmwareVersion(3, 4, 1).build();
  MetadataCompressor::compress(dataPb.mutable_metadata(), metadata);

  const auto data = DataDecompressor::decompress(dataPb);

  ASSERT_TRUE(data.metadata.has_value());
  EXPECT_EQ(data.metadata->timezoneOffsetInMin, 400);
  EXPECT_EQ(data.metadata->pcoreVersion, PcoreVersion::asVersion());
  EXPECT_EQ(data.metadata->minReaderVersion, PcoreMinReaderVersion::asVersion());
  ASSERT_TRUE(data.metadata->device.has_value());
  EXPECT_EQ(data.metadata->device->name, "ABC");
  EXPECT_EQ(data.metadata->device->manufacturer, "XYZ");
  EXPECT_EQ(data.metadata->device->id, "123");
  EXPECT_EQ(data.metadata->device->firmwareVersion, (Version{3, 4, 1}));
}

TEST(DataDecompressorTest, WithoutMetadataTest) {
  const auto data = DataDecompressor::decompress(TestData::buildDataPb(1, {1}, {0}, {0}, {5}));
  EXPECT_FALSE(data.metadata.has_value());
  EXPECT_EQ(data.timestamps, (UnixTimestamps{1}));
}

TEST(DataDecompressorTest, MetadataWithoutVersionAndDeviceTest) {
  auto dataPb = TestData::buildDataPb(1, {1}, {0}, {0}, {5});
  dataPb.mutable_metadata()->set_timezone_offset_min(-60);

  const auto data = DataDecompressor::decompress(dataPb);

  ASSERT_TRUE(data.metadata.has_value());
  EXPECT_EQ(data.metadata->timezoneOffsetInMin, -60);
  EXPECT_FALSE(data.metadata->pcoreVersion.has_value());
  EXPECT_FALSE(data.metadata->device.has_value());
  EXPECT_FALSE(data.metadata->minReaderVersion.has_value());
}

TEST(DataDecompressorTest, UnixTimestampBeyondInt64Test) {
  // C++-specific: the decompressed timestamps are signed 64-bit integers
  constexpr auto max = static_cast<uint64_t>(std::numeric_limits<int64_t>::max());
  EXPECT_NO_THROW((void)DataDecompressor::decompress(TestData::buildDataPb(max, {1}, {0}, {0}, {1})));
  EXPECT_NO_THROW((void)DataDecompressor::decompress(TestData::buildDataPb(max - 20, {3}, {10}, {0}, {1, 1, 1})));
  EXPECT_THROW((void)DataDecompressor::decompress(TestData::buildDataPb(max + 1, {1}, {0}, {0}, {1})), WrongValueException);
  EXPECT_THROW((void)DataDecompressor::decompress(TestData::buildDataPb(std::numeric_limits<uint64_t>::max(), {1}, {0}, {0}, {1})), WrongValueException);
  // the first timestamp fits, the last one does not
  EXPECT_THROW((void)DataDecompressor::decompress(TestData::buildDataPb(max - 20, {3}, {11}, {0}, {1, 1, 1})), WrongValueException);
  EXPECT_THROW((void)DataDecompressor::decompress(TestData::buildDataPb(max - 20, {1, 1}, {0, 0}, {0, 21}, {1, 1})), WrongValueException);
}

TEST(DataDecompressorTest, LargestUint32ValuesDoNotOverflowTest) {
  // the arithmetic of the validation does not overflow for the largest uint32 values
  constexpr auto uint32Max = std::numeric_limits<uint32_t>::max();
  EXPECT_THROW((void)DataDecompressor::decompress(TestData::buildDataPb(0, {uint32Max, uint32Max}, {uint32Max, uint32Max}, {0, uint32Max}, {1})), InvalidDataException);
}

TEST(DataDecompressorTest, EmptyDataTest) {
  EXPECT_THROW((void)DataDecompressor::decompress(DataPb()), InvalidDataException);
}

TEST(DataDecompressorTest, OutputParameterIsOverwrittenTest) {
  Data data = TestData::buildNormalData();
  DataDecompressor::decompress(data, TestData::buildDataPb(5, {1}, {0}, {0}, {7}));
  EXPECT_FALSE(data.metadata.has_value());
  EXPECT_EQ(data.timestamps, (UnixTimestamps{5}));
  ASSERT_EQ(data.sensors.size(), 1u);
  EXPECT_EQ(std::get<IntValues>(*data.sensors[0].values), (IntValues{7}));
}

TEST(DataDecompressorTest, AllocatingFunctionsAreNotNoexceptTest) {
  // C++-specific: a function that allocates memory must be able to throw std::bad_alloc; from a noexcept function it would
  // terminate the process instead
  static_assert(!noexcept(SensorDecompressor::decompressIntValues(std::declval<const IntValues&>())));
  static_assert(!noexcept(SensorDecompressor::decompressDoubleValues(std::declval<const DoubleValues&>())));
  static_assert(!noexcept(DataDecompressor::decompress(std::declval<const DataPb&>())));
}
