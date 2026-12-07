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
#include "builder/DataBuilder.h"
#include "builder/MetadataBuilder.h"
#include "builder/SensorBuilder.h"
#include "compressor/DataCompressor.h"
#include "compressor/DeviceCompressor.h"
#include "compressor/MetadataCompressor.h"
#include "compressor/SensorCompressor.h"
#include "compressor/TimestampsCompressor.h"
#include "decompressor/DataDecompressor.h"
#include "helpers/TestData.h"

using namespace PCore;

/*
 * Tests without counterpart in the spec test cases (unittest/ of the pcore specification), which are run by specTest.
 */

namespace {
  Data dataWithDoubleValues(const DoubleValues& values) {
    return DataBuilder().withTimestamps({1, 2, 3}).withSensor(SensorBuilder().withDoubleValues(values).withElectrocardiogramChannel(1).build()).build();
  }
}  // namespace

TEST(DataCompressorTest, NonFiniteDoubleValueTest) {
  // not covered by the spec test cases, because JSON cannot represent NaN and Infinity
  EXPECT_THROW((void)DataCompressor::compress(dataWithDoubleValues({1, std::numeric_limits<double>::quiet_NaN(), 3})), WrongValueException);
  EXPECT_THROW((void)DataCompressor::compress(dataWithDoubleValues({1, std::numeric_limits<double>::infinity(), 3})), WrongValueException);
  EXPECT_THROW((void)DataCompressor::compress(dataWithDoubleValues({1, -std::numeric_limits<double>::infinity(), 3})), WrongValueException);
  EXPECT_NO_THROW((void)DataCompressor::compress(dataWithDoubleValues({1, std::numeric_limits<double>::max(), -0.0})));
}

TEST(DataCompressorTest, CompressesMetadataWithCurrentPcoreVersionTest) {
  auto data = TestData::buildNormalData();
  const auto dataPb = DataCompressor::compress(data);

  TestData::expectCurrentPcoreVersion(dataPb.metadata().pcore_version());
  TestData::expectCurrentMinReaderVersion(dataPb.metadata().min_reader_version());
  EXPECT_EQ(dataPb.metadata().timezone_offset_min(), 400);
  EXPECT_EQ(dataPb.metadata().device().name(), "xyz");
  EXPECT_EQ(dataPb.metadata().device().manufacturer(), "ABC");
  EXPECT_EQ(dataPb.metadata().device().id(), "123");
  EXPECT_EQ(dataPb.metadata().device().firmware_version().major(), 3u);
  EXPECT_EQ(dataPb.metadata().device().firmware_version().minor(), 2u);
  EXPECT_EQ(dataPb.metadata().device().firmware_version().patch(), 1u);
}

TEST(DataCompressorTest, OverwritesOutdatedPcoreVersionTest) {
  // the MetadataBuilder already sets the current versions, so only an input with other versions shows that the compressor sets
  // them: an older pcore version of the same major version, and a minimum reader version, which is not considered when compressing
  auto metadata = MetadataBuilder().withTimezoneOffset(60).build();
  metadata.pcoreVersion = Version{2, 1, 0};
  metadata.minReaderVersion = Version{PcoreVersion::major + 1, 0, 0};
  const auto data = DataBuilder().withMetadata(metadata).withTimestamps({1}).withSensor(SensorBuilder().withIntValues({1}).withElectrocardiogramChannel(1).build()).build();

  const auto dataPb = DataCompressor::compress(data);

  TestData::expectCurrentPcoreVersion(dataPb.metadata().pcore_version());
  TestData::expectCurrentMinReaderVersion(dataPb.metadata().min_reader_version());
  EXPECT_EQ(dataPb.metadata().timezone_offset_min(), 60);
  EXPECT_FALSE(dataPb.metadata().has_device());
}

TEST(DataCompressorTest, SetsPcoreVersionWithoutMetadataTest) {
  const auto data = DataBuilder().withTimestamps({1}).withSensor(SensorBuilder().withIntValues({1}).withElectrocardiogramChannel(1).build()).build();

  const auto dataPb = DataCompressor::compress(data);

  ASSERT_TRUE(dataPb.has_metadata());
  TestData::expectCurrentPcoreVersion(dataPb.metadata().pcore_version());
  TestData::expectCurrentMinReaderVersion(dataPb.metadata().min_reader_version());
  EXPECT_EQ(dataPb.metadata().timezone_offset_min(), 0);
  EXPECT_FALSE(dataPb.metadata().has_device());
}

TEST(DataCompressorTest, DeviceWithoutFirmwareVersionTest) {
  Metadata metadata;
  metadata.device = Device{"name", "manufacturer", "id", std::nullopt};
  const auto data = DataBuilder().withMetadata(metadata).withTimestamps({1}).withSensor(SensorBuilder().withIntValues({1}).withElectrocardiogramChannel(1).build()).build();

  const auto dataPb = DataCompressor::compress(data);

  ASSERT_TRUE(dataPb.metadata().has_device());
  EXPECT_FALSE(dataPb.metadata().device().has_firmware_version());
}

TEST(DataCompressorTest, OutputParameterIsClearedTest) {
  auto dataPb = DataCompressor::compress(TestData::buildNormalData());
  ASSERT_EQ(dataPb.sensors_size(), 4);

  DataCompressor::compress(&dataPb, DataBuilder().withTimestamps({5}).withSensor(SensorBuilder().withIntValues({1}).withElectrocardiogramChannel(1).build()).build());

  EXPECT_EQ(dataPb.sensors_size(), 1);
  EXPECT_FALSE(dataPb.metadata().has_device());
}

TEST(DataCompressorTest, InvalidDataLeavesOutputUnchangedTest) {
  auto dataPb = DataCompressor::compress(TestData::buildNormalData());
  const auto expectedPb = dataPb;

  EXPECT_THROW(DataCompressor::compress(&dataPb, Data{}), InvalidDataException);

  EXPECT_EQ(dataPb.SerializeAsString(), expectedPb.SerializeAsString());
}

TEST(DataCompressorTest, Int64LimitsTest) {
  // C++-specific: unlike pcore_ts, which is limited to ±(2^53 - 1), the full int64 range is supported
  constexpr auto min = std::numeric_limits<int64_t>::min();
  constexpr auto max = std::numeric_limits<int64_t>::max();
  const auto data = DataBuilder()
                        .withTimestamps({0, max})
                        .withSensor(SensorBuilder().withIntValues({min, -1}).withElectrocardiogramChannel(1).build())
                        .withSensor(SensorBuilder().withIntValues({max, 0}).withElectrocardiogramChannel(2).build())
                        .build();
  // the duration between the timestamps does not fit into uint32
  EXPECT_THROW((void)DataCompressor::compress(data), WrongValueException);

  auto validData = data;
  validData.timestamps = {max - 1, max};
  const auto dataPb = DataCompressor::compress(validData);
  EXPECT_EQ(dataPb.compressed_timestamps_container().first_unix_timestamp_ms(), static_cast<uint64_t>(max - 1));
  EXPECT_TRUE(DataDecompressor::decompress(dataPb).sensors == validData.sensors);
}

TEST(DataCompressorTest, RoundTripTest) {
  const auto data = TestData::buildNormalData();
  EXPECT_TRUE(DataDecompressor::decompress(DataCompressor::compress(data)) == data);
}

TEST(DataCompressorTest, AllocatingFunctionsAreNotNoexceptTest) {
  // C++-specific: a function that allocates memory must be able to throw std::bad_alloc; from a noexcept function it would
  // terminate the process instead
  static_assert(!noexcept(SensorCompressor::compressIntValues(std::declval<const IntValues&>())));
  static_assert(!noexcept(SensorCompressor::compressDoubleValues(std::declval<const DoubleValues&>())));
  static_assert(!noexcept(DataCompressor::compress(std::declval<const Data&>())));
}

/*
 * The lower-level compressors expect valid data, but they are public and must neither have undefined behavior nor keep
 * content of an earlier call (D5 of the review of 2026-11-30).
 */

TEST(LowLevelCompressorTest, TimestampsWithExtremeValuesTest) {
  // not valid (the differences do not fit into int64), but calculated without undefined behavior; the sanitizer job checks it
  constexpr auto min = std::numeric_limits<int64_t>::min();
  constexpr auto max = std::numeric_limits<int64_t>::max();
  EXPECT_EQ(TimestampsCompressor::findSectionIdxs({min, max}), SectionIdxs{0});
  EXPECT_EQ(TimestampsCompressor::compress({min, 0, max}).sectionsSizes, (std::vector<uint64_t>{2, 1}));
  // negative differences, which valid timestamps never have, come out as in signed arithmetic
  EXPECT_EQ(TimestampsCompressor::compress({30, 20, 10}).innerSectionsDurationsInMs, (std::vector<int64_t>{-10}));
}

TEST(LowLevelCompressorTest, CompressorsClearTheirTargetTest) {
  CompressedTimestampsContainerPb containerPb;
  TimestampsCompressor::compress(&containerPb, {1000, 1010, 1020});
  TimestampsCompressor::compress(&containerPb, {1000, 1010});
  EXPECT_EQ(containerPb.sections_sizes_size(), 1);
  EXPECT_EQ(containerPb.sections_sizes(0), 2u);

  SensorPb sensorPb;
  SensorCompressor::compress(&sensorPb, SensorBuilder().withIntValues({1, 2, 3}).withElectrocardiogramChannel(1).build());
  SensorCompressor::compress(&sensorPb, SensorBuilder().withDoubleValues({1.5}).withPhotoplethysmographWavelength(530).build());
  EXPECT_FALSE(sensorPb.has_electrocardiogram());
  EXPECT_FALSE(sensorPb.has_int_values_container());
  EXPECT_EQ(sensorPb.double_values_container().values_size(), 1);
  EXPECT_EQ(sensorPb.photoplethysmograph().wavelength_nm(), 530u);

  MetadataPb metadataPb;
  MetadataCompressor::compress(&metadataPb, MetadataBuilder().withTimezoneOffset(60).withDeviceName("xyz").withDeviceFirmwareVersion(1, 2, 3).build());
  MetadataCompressor::compress(&metadataPb, std::nullopt);
  EXPECT_EQ(metadataPb.timezone_offset_min(), 0);
  EXPECT_FALSE(metadataPb.has_device());
  TestData::expectCurrentPcoreVersion(metadataPb.pcore_version());
  TestData::expectCurrentMinReaderVersion(metadataPb.min_reader_version());

  DevicePb devicePb;
  DeviceCompressor::compress(&devicePb, Device{"xyz", "ABC", "123", Version{1, 2, 3}});
  DeviceCompressor::compress(&devicePb, Device{"uvw", "", "", std::nullopt});
  EXPECT_EQ(devicePb.name(), "uvw");
  EXPECT_FALSE(devicePb.has_firmware_version());
}
