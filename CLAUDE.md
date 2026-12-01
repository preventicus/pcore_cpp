# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

`pcore_cpp` — C++17 library for compressing, decompressing, validating, reading and writing biomedical time-series data (PPG, ACC, ECG) in the pcore protobuf format. It builds the static library `pcore_extern` (file `libpcore_extern.a`), plus tests and examples; there is no application.

This repo is **one implementation of a language-agnostic format spec**. Two sibling checkouts matter:

- `../pcore` (`github.com/preventicus/pcore`) — the **normative spec**: `protobuf_definitions/pcore.proto`, `README.md` (pseudocode of every algorithm, the numbered validation rules with the exception per rule, the test file format) and `unittest/**/*.json` (the cross-language test cases). When behavior is in question, the spec decides, not this code.
- `../pcore_ts` (`github.com/preventicus/pcore_ts`) — the TypeScript implementation and **functional reference**. This library is meant to behave like it (same API concepts, same validation, same JSON forms); deviations are C++-specific and listed below.

`.pcore-version` (currently `v2.1.0`) names the tag of the spec repo this library implements. CMake fetches exactly that tag (FetchContent, not the sibling checkout; deliberately by tag and not by commit hash, as in pcore_ts: a moved tag is moved on purpose), compiles the proto from it, generates `PcoreVersion.h` from it and runs the spec test cases of it. To move to a new spec version: bump `.pcore-version`, reconfigure, make `specTest` green.

## Commands

```bash
make unittest                       # mkdir build, cmake, make -j 8, ctest (= CI test-job); Release unless -DCMAKE_BUILD_TYPE is given
make format                         # clang-format -i on src, include, test, examples (= CI style-job, must leave no diff)
make doxygen                        # html/ from include/
make sanitize                       # tests with AddressSanitizer + UndefinedBehaviorSanitizer in build-sanitize/ (= CI sanitizer-job)

cmake -S . -B build && cmake --build build -j 8
./build/test/bin/unitTest        # tests of this implementation
./build/test/bin/specTest           # the 165 spec test cases from unittest/**/*.json
./build/test/bin/specTest --gtest_filter='*MaxTimeZoneOffsetTest*'   # one spec case by name
./build/bin/pcore_file_example      # also pcore_inspector_example, pcore_converter_example (write into the cwd)
```

Building needs CMake ≥ 3.24 (`CMAKE_MINIMUM_REQUIRED` in `CMakeLists.txt`). The CI image is built from `docker/` and holds exactly that version; its tag in `docker/deploy.env` and in `.gitlab-ci.yml` must be the same, and after changing `docker/Dockerfile` the image has to be built and pushed (`cd docker && make build push`) before the CI can use it.

Configuring needs network access (github.com) for FetchContent: the spec tag, googletest 1.12.1 and nlohmann/json 3.11.3. Protobuf **3.21.9** comes from the submodule `external/google-protobuf` (`git submodule update --init --recursive`) and is built once at configure time into `build/google/protobuf` by `scripts/install_protobuf.sh` (skipped when exactly this submodule commit and build type are already installed; the script records them in `build/google/protobuf/.install_protobuf_stamp` and builds protobuf again when they change or when an earlier build was interrupted). Generated code (`pcore.pb.h/.cc`, `PcoreVersion.h`) goes to `build/generated/pcore/` — never into the source tree, never hand-edited.

macOS note: the protobuf build caches the SDK path (e.g. `libz.tbd` of a specific `MacOSX15.x.sdk`). After an Xcode update, delete `build/CMakeCache.txt` (or `build/` completely) if linking fails with a missing `…/MacOSX<old>.sdk/usr/lib/libz.tbd`. Inside Claude Code's sandbox `xcrun` prints harmless cache warnings.

## Architecture

```
Data (models/)  --DataCompressor::compress-->    DataPb (protobuf)  <--> .pcore binary (PcoreFile)
Data            <--DataDecompressor::decompress-- DataPb             <--> JSON, two forms (Converter)
                      both validate first with Inspector
```

- **`include/models/`** — the decompressed domain types, plain structs with `operator==`: `Data { std::optional<Metadata>, UnixTimestamps (int64_t), Sensors }`, `Sensor { Values = optional<variant<IntValues, DoubleValues>>, SensorType = optional<variant<Accelerometer, Photoplethysmograph, Electrocardiogram>> }`, `Photoplethysmograph { Light = optional<variant<Wavelength, Color>>, channel }`, `Accelerometer { type, channel }`, `Electrocardiogram { channel }`, `Metadata { timezoneOffsetInMin, optional pcoreVersion, optional Device }`. `holds<T>(optional<variant>)` (`OptionalVariant.h`) and `typeHolds<T>()` / `valuesHolds<T>()` / `lightHolds<T>()` unwrap the unions. Enums are the protobuf enums (`AccelerometerType`, `Color`); write their values with the nested constants of the generated classes (`AccelerometerPb::TYPE_X_COORDINATE`, `PhotoplethysmographPb::COLOR_RED`). `Sensor::type` and `Accelerometer::type` are named like the fields in `pcore.proto` (`oneof type`, `Type type`) and in pcore_ts.
- **`include/ProtobufDefinitions.h`** — the single seam to the generated code: short aliases `DataPb`, `SensorPb`, `MetadataPb`, … Use them instead of `com::preventicus::pcore::…`, also for the enums and their functions: `AccelerometerPb::Type` / `Type_Name` / `Type_Parse`, `PhotoplethysmographPb::Color` / `Color_Name` / `Color_Parse` (nested names of the generated classes). Only `ProtobufDefinitions.h` names the package.
- **`compressor/` and `decompressor/`** — one static class per message (`XCompressor::compress(XPb*, const X&)`, `XDecompressor::decompress(X&, const XPb&)`), the exact inverses of each other; round-trip fidelity is the core invariant. `DataCompressor`/`DataDecompressor` also have by-value overloads. `TimestampsCompressor::findSectionIdxs` / `compress(const UnixTimestamps&)`, `SensorCompressor::compressIntValues`, `TimestampsDecompressor::decompress` and `SensorDecompressor::decompressIntValues` are close transliterations of the spec pseudocode (`FindSectionIndices`, `CompressTimestamps`, …) — change the pseudocode upstream first and keep the structure recognizable. `MetadataCompressor` always stamps `PcoreVersion` (from `.pcore-version`); the device is only written if set.
- **`tools/inspector/Inspector`** — (a) getters on compressed data without decompressing (`getFirstUnixTimestamp`, `getLastUnixTimestamp`, `getNumberOfSections`, `getNumberOfElements`, `getSensorTypes`; they expect valid data and do not validate) and (b) **the validation gate** `validateDecompressed(const Data&)` / `validateCompressed(const DataPb&)`.
- **`tools/file/PcoreFile`** — `writePcoreBinary` validates (no invalid file is written); `readPcoreBinary(path)` validates after decoding; `readPcoreBinary(path, {false})` (`ReadPcoreBinaryOptions::validate`) skips it, only for examining a rejected file. `decodePcoreBinary(bytes, options)` does the same for bytes instead of a path (as in pcore_ts); both share `decodeAndValidate` in `PcoreFile.cpp`. Undecodable content → `InvalidDataException`; file-system errors → `std::system_error`. `writePcoreJson`/`readPcoreJson` only move strings. Both write functions replace a file as a whole (temporary file `<path>.tmp-<number>` next to it, `fsync`, `rename`), so a failed write leaves the old file intact; pcore_ts does the same (`PcoreFile.replaceFile`). A new file gets mode `0600` (health data), an existing file keeps its permissions.
- **`tools/converter/Converter` + `DataForm`** — `DataForm::Compressed` is the **protobuf JSON format** (`MessageToJsonString` / `JsonStringToMessage` with `ignore_unknown_fields`), readable by every protobuf implementation; `DataForm::Decompressed` is the human-readable form shared with pcore_ts (`timestamps`, `sensors[{valuesType, values, <sensorType>: {...}}]`, enum names without prefix such as `"GREEN"`, `"X_COORDINATE"`; unknown names become `UNSPECIFIED` and are rejected by rule 12; an enum value without name in this library, e.g. an accelerometer type of a newer spec version, is written and read as number (`"type": 99`), as in pcore_ts and the protobuf JSON format). Written with `nlohmann::ordered_json` so the key order matches pcore_ts. `convertFromJson` recognizes the form by `compressedTimestampsContainer`/`compressed_timestamps_container`; malformed JSON → `InvalidDataException`. The metadata of decompressed JSON is read by the protobuf JSON reader, after `reducedToMessageFields` has reduced it to the fields of `MetadataPb`: JSON of foreign origin can be nested arbitrarily deep and must never be written as text (`dump()`, which is recursive) or walked recursively as it is.
- **`builder/`** — `DataBuilder`, `MetadataBuilder`, `SensorBuilder` with the same `with…` methods as pcore_ts (default channel 0; `MetadataBuilder` sets `PcoreVersion` and the device only if a device property was given).
- **`include/Pcore.h`** — umbrella header of the public API.

### Validation is centralized, and callers rely on it

`DataCompressor::compress` calls `Inspector::validateDecompressed` and `DataDecompressor::decompress` calls `Inspector::validateCompressed` as their first statement; `PcoreFile` and `Converter` validate at their boundaries. Add new rules to `Inspector`, not to the (de)compressors, and do not remove those leading calls. The lower-level (de)compressors assume valid input: differences and sums of timestamps and integer values are calculated unsigned, so that an overflow wraps around instead of being UB (`differenceInMs` in `TimestampsCompressor.cpp`); the decompressors trust the sizes in the data. Every compressor clears its target message first and every decompressor overwrites its target, so both can be called repeatedly with the same target.

The two functions implement the numbered rule lists of `../pcore/README.md` ("Validation → Compression / Decompression") **in the listed order**, each marked with a `// Rule n` comment, with the exception type the spec assigns (`InvalidDataException` = structurally inconsistent, `WrongValueException` = single value out of range; both in `Exceptions.h`, message `"<function>: <message>"`). All arithmetic is 64-bit or wider and overflow-safe (`__builtin_*_overflow`, `unsigned __int128`), as the spec demands. Sensor type and identification uniqueness are checked only when compressing (legacy files without `channel`); PPG light and allowed sensor values (rules 11/12) in both directions.

### C++-specific deviations (keep them marked in the code)

- `UnixTimestamp` is `int64_t` (the spec demands signed 64-bit arithmetic; `NegativeUnixTimestampTest` needs negative input). `validateCompressed` therefore additionally rejects decompressed timestamps beyond `INT64_MAX` with `WrongValueException` (marked `// C++-specific`).
- Unlike pcore_ts (limited to ±(2^53 − 1)), the full int64 range is supported, also in JSON. Consequently a 64-bit integer that does not fit into its protobuf type in **compressed** JSON is a parse error of the protobuf JSON reader (`InvalidDataException`), whereas in the **decompressed** form integers that do not fit (non-integral numbers, beyond int64, channel/wavelength outside uint32) are `WrongValueException`. Integers written with a decimal point or an exponent (`10.0`, `1e1`) are accepted there as in pcore_ts, but only up to 2^53, the range in which a double holds every integer exactly; without decimal point the full int64 range is read exactly. In the compressed form both libraries already behave alike (the protobuf JSON readers accept `10.0`).
- The device strings (name, manufacturer, id) must be valid UTF-8 (`Inspector::checkDeviceStrings`, `WrongValueException`, in both validation functions). Protobuf requires it of string fields but only logs an error when writing and rejects the file when reading. A `std::string` can hold any bytes (e.g. Latin-1 from a device); in pcore_ts every string is valid UTF-8, so pcore_ts needs no such check. The spec has no test case, since its JSON test files cannot hold invalid UTF-8.
- Size limits of protobuf: `validateDecompressed` rejects more than 2^31 − 1 Unix timestamps (`InvalidDataException`), the number of elements a repeated field can hold. `writePcoreBinary` rejects data whose serialized size is 2 GiB or more, and `readPcoreBinary` rejects such a file before reading it (both `InvalidDataException`); these limits are checked in `PcoreFile`, not in the `Inspector`, since only the binary form has them. pcore_ts never gets near them: its protobuf-ts writer runs out of memory (a fatal error of Node.js) from a few hundred MiB of values in one sensor, see `docs/known-issues.md` in pcore_ts.
- A JSON number that does not fit into a double (e.g. `1e999`) is valid JSON, but nlohmann/json does not read it. `convertFromJson` throws `WrongValueException` for it wherever it stands. pcore_ts reads it as `Infinity`, which gives the same exception for sensor values and timestamps, but `InvalidDataException` in a metadata field and no error in an unknown field.
- Decompressed JSON prints doubles the nlohmann way (`3.0` where JavaScript writes `3`); both libraries read either.

## Tests

- **`test/spec/`** (`specTest`) reads the JSON files of the pinned spec tag at runtime (path via the compile definition `PCORE_SPEC_UNITTEST_DIR`) and instantiates one parametrized gtest per case, named exactly like the spec case (`Spec/CompressDataValidation.Spec/MaxTimeZoneOffsetTest`). `SpecTestCase.cpp` converts the test format (see spec README "Test Specifications"): short-form `int_values`/`double_values` become ECG sensors with distinct channels, the sensor type of explicit `sensors` entries is parsed with the protobuf JSON parser. Never hand-copy spec cases into C++ tests — **adding a behavior means adding the case upstream in `unittest/` first**, otherwise the implementations diverge.
- **`unitTest`** (`test/compressor`, `test/decompressor`, `test/tools`, `test/builder`) holds only tests without spec counterpart: the exception message format (`test/test_Exceptions.cpp`), NaN/±Infinity (JSON cannot express them), metadata handling, C++-specific int64 limits, file handling, Converter (ported from `../pcore_ts/tests/tools/converter/Converter.test.ts` with the same test names where a counterpart exists), Inspector getters, builders. Shared fixtures are in `test/helpers/TestData.*` (`buildNormalData` as in pcore_ts). File tests write into a fresh `mkdtemp` directory and remove it.
- Interop with pcore_ts was verified manually: binary files written by both are byte-identical, and each reads the other's binary, compressed and decompressed JSON.

## Conventions

- `.clang-format` (2-space indent, column limit 200, `NamespaceIndentation: All`, attached braces); run `make format` before committing — CI fails on any diff.
- Every source file starts with the BSD-3-Clause license header (copy it from an existing file); CMake files use the `#[[ … ]]` variant.
- Code comments and Doxygen (`@brief`, `@param`, `@return`, `@throws`) in English; public headers are documented.
- Everything lives in `namespace PCore`. Only the namespace is spelled `PCore`; every other name writes the word as `Pcore` (`PcoreFile`, `PcoreVersion`, `Pcore.h`, `readPcoreBinary`). Headers never `using namespace` at global scope (`.cpp` files may). Include paths are relative to `include/` (`"compressor/DataCompressor.h"`). Protobuf types/variables carry the suffix `Pb`; units are suffixes (`InMs`, `InMin`, `Nm`).
- Exception messages never quote values of the input (data values, device strings, unknown `valuesType`, the message of a protobuf status, which quotes the value it could not read); name the field instead (`describeFailedRead` in `Converter.cpp`). Allowed: the path in `PcoreFile`, the sensor type and channel in the identification of rule 10. pcore_ts follows the same rule.
- Commit subjects are prefixed with the ticket id from the branch name (e.g. `FOR-138 …`), unless the user names another ticket for the commit.
- The project must stay usable as a part of another CMake project: tests and examples are built only if `PCORE_BUILD_TESTS` / `PCORE_BUILD_EXAMPLES` are on (default: only in a build of its own, `PROJECT_IS_TOP_LEVEL`). Compile options go to the targets of this project with `TARGET_COMPILE_OPTIONS(… ${PCORE_COMPILE_OPTIONS})`, never into `CMAKE_CXX_FLAGS`, and outputs go below `PROJECT_BINARY_DIR`, never `CMAKE_BINARY_DIR`.
- The library version (`PCORE_CPP_VERSION_*` in `CMakeLists.txt`) is independent of the spec version in `.pcore-version` and is only raised when the user says so.
