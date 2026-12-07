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

#include <google/protobuf/util/message_differencer.h>
#include <gtest/gtest.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <unistd.h>
#include <csignal>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <string_view>
#include <system_error>
#include <vector>
#include "Exceptions.h"
#include "PcoreVersion.h"
#include "builder/DataBuilder.h"
#include "builder/SensorBuilder.h"
#include "compressor/DataCompressor.h"
#include "decompressor/DataDecompressor.h"
#include "helpers/TestData.h"
#include "tools/converter/Converter.h"
#include "tools/file/PcoreFile.h"

using namespace PCore;
namespace fs = std::filesystem;
using google::protobuf::util::MessageDifferencer;

/*
 * The spec does not cover file handling, so these tests have no spec counterpart.
 * Every run writes its files into a fresh directory, so no file of an earlier run can make a test pass.
 */
class PcoreFileTest : public testing::Test {
 protected:
  static void SetUpTestSuite() {
    std::string pattern = (fs::temp_directory_path() / "pcore-file-test-XXXXXX").string();
    ASSERT_NE(mkdtemp(pattern.data()), nullptr);
    directory = pattern;
  }

  static void TearDownTestSuite() { fs::remove_all(directory); }

  static std::string path(const std::string& name) { return (directory / name).string(); }

  static void writeRaw(const std::string& name, const std::string& raw) {
    std::ofstream stream(path(name), std::ios::binary);
    stream << raw;
  }

  static std::string readRaw(const std::string& name) {
    std::ifstream stream(path(name), std::ios::binary);
    return {std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()};
  }

  // the names of the files in the test directory that start with prefix
  static std::vector<std::string> filesStartingWith(const std::string& prefix) {
    std::vector<std::string> names;
    for (const auto& entry : fs::directory_iterator(directory)) {
      if (entry.path().filename().string().rfind(prefix, 0) == 0) {
        names.push_back(entry.path().filename().string());
      }
    }
    return names;
  }

  static inline fs::path directory;
};

TEST_F(PcoreFileTest, PcoreEmptyDataTest) {
  // empty data is not valid since pcore 2.1.0 and is not written
  EXPECT_THROW(PcoreFile::writePcoreBinary(DataPb(), path("emptyTest.pcore")), InvalidDataException);
  EXPECT_THROW(PcoreFile::writePcoreBinary(Data(), path("emptyTest.pcore")), InvalidDataException);
  EXPECT_FALSE(fs::exists(path("emptyTest.pcore")));
}

TEST_F(PcoreFileTest, PcoreWriteDecompressedDataTest) {
  // the data is compressed by writePcoreBinary itself and stamped with the implemented versions
  auto data = TestData::buildNormalData();
  data.metadata->pcoreVersion = Version{2, 1, 0};
  data.metadata->minReaderVersion = std::nullopt;
  PcoreFile::writePcoreBinary(data, path("decompressedDataTest.pcore"));

  const auto dataReadPb = PcoreFile::readPcoreBinary(path("decompressedDataTest.pcore"));
  EXPECT_TRUE(MessageDifferencer::Equals(dataReadPb, DataCompressor::compress(data)));
  TestData::expectCurrentPcoreVersion(dataReadPb.metadata().pcore_version());
  TestData::expectCurrentMinReaderVersion(dataReadPb.metadata().min_reader_version());
}

TEST_F(PcoreFileTest, PcoreWriteCompressedDataCompressesItAgainTest) {
  // rule for writing of the pcore specification (no spec test cases): only data that this library has compressed itself is
  // written, so compressed data is decompressed and compressed again. A file of version 2.1.0 is read with its version and
  // written as a file of the implemented version.
  const auto olderDataPb = TestData::compressedEcgDataWithVersions(Version{2, 1, 0}, std::nullopt);
  writeRaw("olderVersionTest.pcore", olderDataPb.SerializeAsString());
  const auto dataReadPb = PcoreFile::readPcoreBinary(path("olderVersionTest.pcore"));
  EXPECT_TRUE(MessageDifferencer::Equals(dataReadPb, olderDataPb));

  PcoreFile::writePcoreBinary(dataReadPb, path("olderVersionSavedTest.pcore"));
  const auto savedPb = PcoreFile::readPcoreBinary(path("olderVersionSavedTest.pcore"));
  TestData::expectCurrentPcoreVersion(savedPb.metadata().pcore_version());
  TestData::expectCurrentMinReaderVersion(savedPb.metadata().min_reader_version());
  EXPECT_TRUE(MessageDifferencer::Equals(savedPb.compressed_timestamps_container(), olderDataPb.compressed_timestamps_container()));
  EXPECT_TRUE(MessageDifferencer::Equals(savedPb.sensors(0), olderDataPb.sensors(0)));

  // a field that this library does not know is not written
  auto withUnknownFieldPb = TestData::compressedEcgData();
  withUnknownFieldPb.GetReflection()->MutableUnknownFields(&withUnknownFieldPb)->AddVarint(100, 1);
  PcoreFile::writePcoreBinary(withUnknownFieldPb, path("unknownFieldTest.pcore"));
  EXPECT_EQ(readRaw("unknownFieldTest.pcore"), TestData::compressedEcgData().SerializeAsString());
}

TEST_F(PcoreFileTest, PcoreWriteCompressedDataRejectedByCompressingTest) {
  // data of a newer version may be read, but not compressed and therefore not written by this library
  const Version implemented = PcoreVersion::asVersion();
  const auto newerDataPb = TestData::compressedEcgDataWithVersions(Version{implemented.major, implemented.minor + 1, 0}, implemented);
  EXPECT_NO_THROW((void)DataDecompressor::decompress(newerDataPb));
  EXPECT_THROW(PcoreFile::writePcoreBinary(newerDataPb, path("newerVersionTest.pcore")), UnsupportedVersionException);
  EXPECT_FALSE(fs::exists(path("newerVersionTest.pcore")));

  // a file written before the channel fields existed, with two sensors of the same identification, may be read, but violates
  // rule 10 for compressing
  auto legacyDataPb = TestData::compressedEcgDataWithVersions(Version{2, 0, 0}, std::nullopt);
  legacyDataPb.add_sensors()->CopyFrom(legacyDataPb.sensors(0));
  EXPECT_NO_THROW((void)DataDecompressor::decompress(legacyDataPb));
  EXPECT_THROW(PcoreFile::writePcoreBinary(legacyDataPb, path("legacyTest.pcore")), InvalidDataException);
  EXPECT_FALSE(fs::exists(path("legacyTest.pcore")));
}

TEST_F(PcoreFileTest, PcoreReadEmptyFileTest) {
  // an empty file decodes to empty data, which is not valid since pcore 2.1.0 and is rejected when reading
  writeRaw("emptyFileTest.pcore", "");
  EXPECT_THROW((void)PcoreFile::readPcoreBinary(path("emptyFileTest.pcore")), InvalidDataException);
}

TEST_F(PcoreFileTest, PcoreReadInvalidDataTest) {
  // a file that can be decoded but holds invalid data is rejected when reading; the files are written without
  // PcoreFile::writePcoreBinary, which would reject them
  auto inconsistentDataPb = TestData::compressedEcgData();
  inconsistentDataPb.mutable_compressed_timestamps_container()->add_inner_sections_durations_ms(1);
  writeRaw("inconsistentTest.pcore", inconsistentDataPb.SerializeAsString());
  auto wrongValueDataPb = TestData::compressedEcgData();
  wrongValueDataPb.mutable_metadata()->set_timezone_offset_min(900);
  writeRaw("wrongValueTest.pcore", wrongValueDataPb.SerializeAsString());

  EXPECT_THROW((void)PcoreFile::readPcoreBinary(path("inconsistentTest.pcore")), InvalidDataException);
  EXPECT_THROW((void)PcoreFile::readPcoreBinary(path("wrongValueTest.pcore")), WrongValueException);
}

TEST_F(PcoreFileTest, PcoreReadWithoutValidationTest) {
  // a file that the validation rejects can still be read for examining it, if the validation is switched off explicitly
  auto invalidDataPb = TestData::compressedEcgData();
  invalidDataPb.mutable_metadata()->set_timezone_offset_min(900);
  const auto raw = invalidDataPb.SerializeAsString();
  writeRaw("withoutValidationTest.pcore", raw);
  writeRaw("withoutValidationTruncatedTest.pcore", raw.substr(0, 10));

  // validating is the default
  EXPECT_THROW((void)PcoreFile::readPcoreBinary(path("withoutValidationTest.pcore")), WrongValueException);
  EXPECT_THROW((void)PcoreFile::readPcoreBinary(path("withoutValidationTest.pcore"), {}), WrongValueException);
  EXPECT_THROW((void)PcoreFile::readPcoreBinary(path("withoutValidationTest.pcore"), {true}), WrongValueException);

  const auto dataReadPb = PcoreFile::readPcoreBinary(path("withoutValidationTest.pcore"), {false});
  EXPECT_EQ(dataReadPb.SerializeAsString(), raw);
  EXPECT_EQ(dataReadPb.metadata().timezone_offset_min(), 900);
  // the data stays invalid for everything that validates
  EXPECT_THROW((void)DataDecompressor::decompress(dataReadPb), WrongValueException);
  // a file that cannot be decoded is rejected in any case
  EXPECT_THROW((void)PcoreFile::readPcoreBinary(path("withoutValidationTruncatedTest.pcore"), {false}), InvalidDataException);
}

TEST_F(PcoreFileTest, PcoreMinimalDataTest) {
  // empty data cannot be compressed since pcore 2.1.0, so the smallest valid data has one timestamp and one sensor
  const auto sensor = SensorBuilder().withIntValues({7}).withElectrocardiogramChannel(1).build();
  const auto dataWritePb = DataCompressor::compress(DataBuilder().withTimestamps({1}).withSensor(sensor).build());

  EXPECT_NO_THROW(PcoreFile::writePcoreBinary(dataWritePb, path("minimalTest.pcore")));
  ASSERT_TRUE(fs::exists(path("minimalTest.pcore")));
  EXPECT_GT(fs::file_size(path("minimalTest.pcore")), 0u);

  const auto dataReadPb = PcoreFile::readPcoreBinary(path("minimalTest.pcore"));
  EXPECT_EQ(dataReadPb.SerializeAsString(), dataWritePb.SerializeAsString());
  TestData::expectCurrentPcoreVersion(dataReadPb.metadata().pcore_version());
  TestData::expectCurrentMinReaderVersion(dataReadPb.metadata().min_reader_version());
}

TEST_F(PcoreFileTest, PcoreTruncatedFileTest) {
  // a file that ends too early, e.g. after an aborted download
  const auto raw = TestData::compressedEcgData().SerializeAsString();
  writeRaw("truncatedFileTest.pcore", raw.substr(0, raw.size() - 1));
  EXPECT_THROW((void)PcoreFile::readPcoreBinary(path("truncatedFileTest.pcore")), InvalidDataException);
}

TEST_F(PcoreFileTest, PcoreForeignFileTest) {
  // a file of another format with the extension .pcore
  writeRaw("foreignFileTest.pcore", "this is not a pcore file");
  EXPECT_THROW((void)PcoreFile::readPcoreBinary(path("foreignFileTest.pcore")), InvalidDataException);
}

TEST_F(PcoreFileTest, PcoreInvalidUtf8IsNotWrittenTest) {
  // C++-specific: protobuf would write a string that is not valid UTF-8, but reject the file when reading it
  auto dataPb = DataCompressor::compress(TestData::buildNormalData());
  dataPb.mutable_metadata()->mutable_device()->set_name("Ger\xE4t");  // Latin-1

  EXPECT_THROW(PcoreFile::writePcoreBinary(dataPb, path("invalidUtf8Test.pcore")), WrongValueException);
  EXPECT_FALSE(fs::exists(path("invalidUtf8Test.pcore")));
}

TEST_F(PcoreFileTest, PcoreOverwriteTest) {
  // an existing file is replaced as a whole, and no temporary file remains
  PcoreFile::writePcoreBinary(DataCompressor::compress(TestData::buildNormalData()), path("overwriteTest.pcore"));
  PcoreFile::writePcoreBinary(TestData::compressedEcgData(), path("overwriteTest.pcore"));

  EXPECT_EQ(readRaw("overwriteTest.pcore"), TestData::compressedEcgData().SerializeAsString());
  EXPECT_EQ(filesStartingWith("overwriteTest.pcore"), std::vector<std::string>{"overwriteTest.pcore"});
}

TEST_F(PcoreFileTest, PcoreFailedWriteKeepsOldFileTest) {
  // Writing fails in the middle of the file, as on a full disk: the old file must stay intact. The limit of the file size
  // of this process makes every write beyond 100 bytes fail with EFBIG; the signal that comes with it is ignored.
  const auto oldContent = TestData::compressedEcgData().SerializeAsString();
  PcoreFile::writePcoreBinary(TestData::compressedEcgData(), path("failedWriteTest.pcore"));
  PcoreFile::writePcoreJson("{\"old\": true}", path("failedWriteTest.json"));
  const auto newDataPb = DataCompressor::compress(TestData::buildNormalData());
  const std::string newJson(1000, ' ');
  ASSERT_LT(oldContent.size(), 100u);
  ASSERT_GT(newDataPb.SerializeAsString().size(), 100u);

  rlimit originalLimit{};
  ASSERT_EQ(getrlimit(RLIMIT_FSIZE, &originalLimit), 0);
  const auto originalHandler = std::signal(SIGXFSZ, SIG_IGN);
  rlimit limit = originalLimit;
  limit.rlim_cur = 100;
  ASSERT_EQ(setrlimit(RLIMIT_FSIZE, &limit), 0);
  bool binaryFailed = false;
  bool jsonFailed = false;
  try {
    PcoreFile::writePcoreBinary(newDataPb, path("failedWriteTest.pcore"));
  } catch (const std::system_error&) {
    binaryFailed = true;
  }
  try {
    PcoreFile::writePcoreJson(newJson, path("failedWriteTest.json"));
  } catch (const std::system_error&) {
    jsonFailed = true;
  }
  setrlimit(RLIMIT_FSIZE, &originalLimit);
  std::signal(SIGXFSZ, originalHandler);

  EXPECT_TRUE(binaryFailed);
  EXPECT_TRUE(jsonFailed);
  EXPECT_EQ(readRaw("failedWriteTest.pcore"), oldContent);
  EXPECT_EQ(readRaw("failedWriteTest.json"), "{\"old\": true}");
  EXPECT_EQ(filesStartingWith("failedWriteTest.pcore"), std::vector<std::string>{"failedWriteTest.pcore"});
  EXPECT_EQ(filesStartingWith("failedWriteTest.json"), std::vector<std::string>{"failedWriteTest.json"});
}

TEST_F(PcoreFileTest, PcoreNewFileOnlyForOwnerTest) {
  // a new file holds health data, so only its owner may read and write it, also if the umask would allow more
  const auto ownerOnly = fs::perms::owner_read | fs::perms::owner_write;
  const auto originalUmask = umask(0);
  PcoreFile::writePcoreBinary(TestData::compressedEcgData(), path("newFileTest.pcore"));
  PcoreFile::writePcoreJson("{}", path("newFileTest.json"));
  umask(originalUmask);

  EXPECT_EQ(fs::status(path("newFileTest.pcore")).permissions(), ownerOnly);
  EXPECT_EQ(fs::status(path("newFileTest.json")).permissions(), ownerOnly);
}

TEST_F(PcoreFileTest, PcoreOverwriteKeepsPermissionsTest) {
  // permissions that were given to a file on purpose, here read access for everybody, are kept when it is written again
  const auto ownerWriteAllRead = fs::perms::owner_read | fs::perms::owner_write | fs::perms::group_read | fs::perms::others_read;
  PcoreFile::writePcoreBinary(TestData::compressedEcgData(), path("permissionsTest.pcore"));
  fs::permissions(path("permissionsTest.pcore"), ownerWriteAllRead);

  PcoreFile::writePcoreBinary(DataCompressor::compress(TestData::buildNormalData()), path("permissionsTest.pcore"));

  EXPECT_EQ(fs::status(path("permissionsTest.pcore")).permissions(), ownerWriteAllRead);
}

TEST_F(PcoreFileTest, PcoreWriteThroughSymbolicLinkTest) {
  // as when writing into a symbolic link, the file it points to is replaced and the link stays
  PcoreFile::writePcoreBinary(DataCompressor::compress(TestData::buildNormalData()), path("linkTargetTest.pcore"));
  fs::create_symlink(path("linkTargetTest.pcore"), path("linkTest.pcore"));

  PcoreFile::writePcoreBinary(TestData::compressedEcgData(), path("linkTest.pcore"));

  EXPECT_TRUE(fs::is_symlink(path("linkTest.pcore")));
  EXPECT_EQ(readRaw("linkTargetTest.pcore"), TestData::compressedEcgData().SerializeAsString());
}

TEST_F(PcoreFileTest, PcoreMissingFileTest) {
  // errors of the file system are reported as std::system_error, not as InvalidDataException
  try {
    (void)PcoreFile::readPcoreBinary(path("missingFileTest.pcore"));
    FAIL() << "no exception";
  } catch (const std::system_error& error) {
    EXPECT_EQ(error.code(), std::errc::no_such_file_or_directory);
  }
  EXPECT_THROW((void)PcoreFile::readPcoreJson(path("missingFileTest.json")), std::system_error);
  EXPECT_THROW(PcoreFile::writePcoreBinary(TestData::compressedEcgData(), path("missingDirectory/test.pcore")), std::system_error);
}

TEST_F(PcoreFileTest, PcoreReadDirectoryTest) {
  // A directory is an error of the file system, as in pcore_ts (EISDIR). It must not be read as an empty file, which would
  // be reported as invalid data or, for JSON, not at all.
  for (const auto& read : std::vector<std::function<void()>>{[] { (void)PcoreFile::readPcoreBinary(directory.string()); }, [] { (void)PcoreFile::readPcoreBinary(directory.string(), {false}); },
                                                             [] { (void)PcoreFile::readPcoreJson(directory.string()); }}) {
    try {
      read();
      FAIL() << "no exception";
    } catch (const std::system_error& error) {
      EXPECT_EQ(error.code(), std::errc::is_a_directory);
    }
  }
}

TEST_F(PcoreFileTest, PcoreReadLargeFileTest) {
  // a file larger than the read buffer of 64 KiB is read completely
  const std::string json(200 * 1024 + 17, 'x');
  PcoreFile::writePcoreJson(json, path("largeTest.json"));
  EXPECT_EQ(PcoreFile::readPcoreJson(path("largeTest.json")), json);
}

TEST_F(PcoreFileTest, PcoreReadTooLargeFileTest) {
  // C++-specific: protobuf cannot parse data of 2 GiB or more. Such a file is rejected before it is read, with a clear message
  // instead of "cannot be decoded". The file is sparse, so it takes no space on the disk.
  { std::ofstream stream(path("tooLargeTest.pcore"), std::ios::binary); }
  fs::resize_file(path("tooLargeTest.pcore"), (std::uintmax_t{3} << 30));
  for (const auto validate : {true, false}) {
    try {
      (void)PcoreFile::readPcoreBinary(path("tooLargeTest.pcore"), {validate});
      FAIL() << "no exception";
    } catch (const InvalidDataException& exception) {
      EXPECT_NE(std::string(exception.what()).find("larger than 2 GiB"), std::string::npos) << exception.what();
    }
  }
  fs::remove(path("tooLargeTest.pcore"));
}

TEST_F(PcoreFileTest, DISABLED_PcoreWriteTooLargeDataTest) {
  // C++-specific: data of 2 GiB or more cannot be serialized by protobuf. Disabled by default, since it needs about 10 GiB of
  // memory (the data is decompressed and compressed again before it is written); run it with --gtest_also_run_disabled_tests.
  constexpr size_t numberOfValues = (size_t{1} << 31) / sizeof(double) + 1;
  DataPb dataPb = TestData::buildTimestampsDataPb(0, {static_cast<uint32_t>(numberOfValues)}, {1}, {0});
  auto* valuesPb = dataPb.add_sensors()->mutable_double_values_container()->mutable_values();
  valuesPb->Resize(static_cast<int>(numberOfValues), 1.5);
  dataPb.mutable_sensors(0)->mutable_electrocardiogram()->set_channel(1);

  try {
    PcoreFile::writePcoreBinary(dataPb, path("tooLargeTest.pcore"));
    FAIL() << "no exception";
  } catch (const InvalidDataException& exception) {
    EXPECT_NE(std::string(exception.what()).find("larger than 2 GiB"), std::string::npos) << exception.what();
  }
  EXPECT_FALSE(fs::exists(path("tooLargeTest.pcore")));
}

TEST_F(PcoreFileTest, PcoreDecodeBinaryTest) {
  // content that is not read from the local disk by PcoreFile, e.g. received over the network, is decoded from bytes with
  // the same checks as readPcoreBinary (as PcoreFileTest.PcoreDecodeBinaryTest in pcore_ts)
  const auto dataPb = TestData::compressedEcgData();
  const auto raw = dataPb.SerializeAsString();

  EXPECT_TRUE(MessageDifferencer::Equals(PcoreFile::decodePcoreBinary(raw), dataPb));
  // a view into a larger buffer and bytes of a std::vector<uint8_t>
  const std::string larger = "xx" + raw + "yy";
  EXPECT_TRUE(MessageDifferencer::Equals(PcoreFile::decodePcoreBinary(std::string_view(larger).substr(2, raw.size())), dataPb));
  const std::vector<uint8_t> bytes(raw.begin(), raw.end());
  EXPECT_TRUE(MessageDifferencer::Equals(PcoreFile::decodePcoreBinary({reinterpret_cast<const char*>(bytes.data()), bytes.size()}), dataPb));
  // the same result as reading the file
  PcoreFile::writePcoreBinary(dataPb, path("decodeBinaryTest.pcore"));
  EXPECT_TRUE(MessageDifferencer::Equals(PcoreFile::decodePcoreBinary(raw), PcoreFile::readPcoreBinary(path("decodeBinaryTest.pcore"))));

  // validating is the default; it can be switched off for examining rejected data
  auto invalidDataPb = dataPb;
  invalidDataPb.mutable_metadata()->set_timezone_offset_min(900);
  const auto invalidRaw = invalidDataPb.SerializeAsString();
  EXPECT_THROW((void)PcoreFile::decodePcoreBinary(invalidRaw), WrongValueException);
  EXPECT_THROW((void)PcoreFile::decodePcoreBinary(invalidRaw, {}), WrongValueException);
  EXPECT_TRUE(MessageDifferencer::Equals(PcoreFile::decodePcoreBinary(invalidRaw, {false}), invalidDataPb));
  EXPECT_THROW((void)PcoreFile::decodePcoreBinary(""), InvalidDataException);

  // content that cannot be decoded is rejected in any case, with the name of this function
  const auto truncated = std::string_view(raw).substr(0, raw.size() - 1);
  EXPECT_THROW((void)PcoreFile::decodePcoreBinary(truncated, {false}), InvalidDataException);
  try {
    (void)PcoreFile::decodePcoreBinary(truncated);
    FAIL() << "no exception";
  } catch (const InvalidDataException& exception) {
    EXPECT_STREQ(exception.what(), "PcoreFile::decodePcoreBinary: The data cannot be decoded as pcore data");
  }
  EXPECT_THROW((void)PcoreFile::decodePcoreBinary("this is not pcore data"), InvalidDataException);
}

TEST_F(PcoreFileTest, PcoreEncodeBinaryTest) {
  // content that is not written to the local disk by PcoreFile, e.g. sent over the network, is encoded to bytes with the same
  // rules as writePcoreBinary (rule for writing of the pcore specification, as PcoreFile.encodePcoreBinary in pcore_ts)
  const auto data = TestData::buildNormalData();
  const auto dataPb = DataCompressor::compress(data);

  // the same bytes as the file written by writePcoreBinary, from decompressed and from compressed data
  PcoreFile::writePcoreBinary(data, path("encodeBinaryDataTest.pcore"));
  EXPECT_EQ(PcoreFile::encodePcoreBinary(data), readRaw("encodeBinaryDataTest.pcore"));
  PcoreFile::writePcoreBinary(dataPb, path("encodeBinaryDataPbTest.pcore"));
  EXPECT_EQ(PcoreFile::encodePcoreBinary(dataPb), readRaw("encodeBinaryDataPbTest.pcore"));

  // data that this library has compressed itself stays unchanged, and decoding the bytes gives the data back
  EXPECT_EQ(PcoreFile::encodePcoreBinary(dataPb), dataPb.SerializeAsString());
  EXPECT_TRUE(MessageDifferencer::Equals(PcoreFile::decodePcoreBinary(PcoreFile::encodePcoreBinary(dataPb)), dataPb));
  EXPECT_TRUE(MessageDifferencer::Equals(PcoreFile::decodePcoreBinary(PcoreFile::encodePcoreBinary(data)), dataPb));

  // data of an older version is encoded as data of the implemented version
  const auto olderDataPb = TestData::compressedEcgDataWithVersions(Version{2, 1, 0}, std::nullopt);
  const auto encodedPb = PcoreFile::decodePcoreBinary(PcoreFile::encodePcoreBinary(olderDataPb));
  TestData::expectCurrentPcoreVersion(encodedPb.metadata().pcore_version());
  TestData::expectCurrentMinReaderVersion(encodedPb.metadata().min_reader_version());
  EXPECT_TRUE(MessageDifferencer::Equals(encodedPb.compressed_timestamps_container(), olderDataPb.compressed_timestamps_container()));
  EXPECT_TRUE(MessageDifferencer::Equals(encodedPb.sensors(0), olderDataPb.sensors(0)));

  // data of a newer version may be read, but not compressed and therefore not encoded
  const Version implemented = PcoreVersion::asVersion();
  const auto newerDataPb = TestData::compressedEcgDataWithVersions(Version{implemented.major, implemented.minor + 1, 0}, implemented);
  EXPECT_THROW((void)PcoreFile::encodePcoreBinary(newerDataPb), UnsupportedVersionException);
  const auto newerData = DataDecompressor::decompress(newerDataPb);
  EXPECT_THROW((void)PcoreFile::encodePcoreBinary(newerData), UnsupportedVersionException);

  // a file written before the channel fields existed, with two sensors of the same identification, violates rule 10 for compressing
  auto legacyDataPb = TestData::compressedEcgDataWithVersions(Version{2, 0, 0}, std::nullopt);
  legacyDataPb.add_sensors()->CopyFrom(legacyDataPb.sensors(0));
  EXPECT_THROW((void)PcoreFile::encodePcoreBinary(legacyDataPb), InvalidDataException);

  // empty data is not valid and is not encoded
  EXPECT_THROW((void)PcoreFile::encodePcoreBinary(DataPb()), InvalidDataException);
  EXPECT_THROW((void)PcoreFile::encodePcoreBinary(Data()), InvalidDataException);
}

TEST_F(PcoreFileTest, DISABLED_PcoreDecodeTooLargeDataTest) {
  // C++-specific: protobuf cannot parse data of 2 GiB or more. Disabled by default, since it needs 2 GiB of memory; run it
  // with --gtest_also_run_disabled_tests.
  const std::string tooLarge((size_t{1} << 31), '\0');
  try {
    (void)PcoreFile::decodePcoreBinary(tooLarge);
    FAIL() << "no exception";
  } catch (const InvalidDataException& exception) {
    EXPECT_NE(std::string(exception.what()).find("larger than 2 GiB"), std::string::npos) << exception.what();
  }
}

TEST_F(PcoreFileTest, PcoreMaxSizeTest) {
  // a reader of files from sources it does not control can limit their size; larger input is rejected before it is decoded
  const auto dataPb = TestData::compressedEcgData();
  const auto raw = dataPb.SerializeAsString();
  PcoreFile::writePcoreBinary(dataPb, path("maxSizeTest.pcore"));
  PcoreFile::writePcoreJson("{\"a\": 1}", path("maxSizeTest.json"));
  const auto expectTooLarge = [](const std::function<void()>& read, const std::string& expectedMessage) {
    try {
      read();
      ADD_FAILURE() << "no exception";
    } catch (const InvalidDataException& exception) {
      EXPECT_NE(std::string(exception.what()).find(expectedMessage), std::string::npos) << exception.what();
    }
  };

  // exactly the size is accepted, one byte less is not; also without validation
  EXPECT_NO_THROW((void)PcoreFile::readPcoreBinary(path("maxSizeTest.pcore"), {true, raw.size()}));
  EXPECT_NO_THROW((void)PcoreFile::decodePcoreBinary(raw, {true, raw.size()}));
  const auto tooSmall = raw.size() - 1;
  const auto message = "larger than the maximum of " + std::to_string(tooSmall) + " bytes given in the options";
  expectTooLarge([&] { (void)PcoreFile::readPcoreBinary(path("maxSizeTest.pcore"), {true, tooSmall}); }, message);
  expectTooLarge([&] { (void)PcoreFile::readPcoreBinary(path("maxSizeTest.pcore"), {false, tooSmall}); }, message);
  expectTooLarge([&] { (void)PcoreFile::decodePcoreBinary(raw, {false, tooSmall}); }, message);

  EXPECT_EQ(PcoreFile::readPcoreJson(path("maxSizeTest.json"), {8}), "{\"a\": 1}");
  expectTooLarge([&] { (void)PcoreFile::readPcoreJson(path("maxSizeTest.json"), {7}); }, "larger than the maximum of 7 bytes");
  // without the option there is no limit for JSON, and the limit of protobuf for binary data
  EXPECT_EQ(PcoreFile::readPcoreJson(path("maxSizeTest.json")), "{\"a\": 1}");
}

TEST_F(PcoreFileTest, PcoreNormalDataTest) {
  const auto dataWritePb = DataCompressor::compress(TestData::buildNormalData());
  PcoreFile::writePcoreBinary(dataWritePb, path("normalTest.pcore"));

  const auto dataReadPb = PcoreFile::readPcoreBinary(path("normalTest.pcore"));

  EXPECT_EQ(dataReadPb.SerializeAsString(), dataWritePb.SerializeAsString());
  ASSERT_EQ(dataReadPb.sensors_size(), 4);
  EXPECT_EQ(dataReadPb.sensors(0).electrocardiogram().channel(), 1u);
  EXPECT_EQ(dataReadPb.sensors(1).photoplethysmograph().color(), PhotoplethysmographPb::COLOR_BLUE);
  EXPECT_EQ(dataReadPb.sensors(2).photoplethysmograph().wavelength_nm(), 700u);
  EXPECT_EQ(dataReadPb.sensors(3).accelerometer().type(), AccelerometerPb::TYPE_Z_COORDINATE);
  EXPECT_TRUE(DataDecompressor::decompress(dataReadPb) == TestData::buildNormalData());
}

TEST_F(PcoreFileTest, PcoreJsonTest) {
  const auto dataPb = DataCompressor::compress(TestData::buildNormalData());
  const auto json = Converter::convertToJson(dataPb, DataForm::Decompressed, 2);

  PcoreFile::writePcoreJson(json, path("normalTest.pcore.json"));

  EXPECT_EQ(PcoreFile::readPcoreJson(path("normalTest.pcore.json")), json);
}
