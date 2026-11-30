# Plan: protobuf-cpp auf pcore 2.1.0 heben (Funktionsgleichheit mit pcore_ts)

## Stand (2026-11-27)

Phasen 0–7 sind umgesetzt und als `04f4feb` (FOR-926) committet. `ctest`: 240 Tests grün (165 Spec-Fälle in `specTest`, 75 eigene in `unitTest`, damals noch `runUnitTest`).
Interop mit pcore_ts in beide Richtungen geprüft (Binärdateien byte-identisch, beide JSON-Formen gegenseitig lesbar).

Abweichungen vom Plan:
- Phasen 1–6 wurden zusammen umgesetzt, weil Modelle, (De-)Kompressoren und Tests ohnehin komplett neu geschrieben wurden; ein
  Zwischenstand „alter Code gegen Proto 2.1.0“ wurde daher nicht separat gebaut.
- `models/CompressedTimestamps.h` bleibt, aber als 64-Bit-Zwischenergebnis von `TimestampsCompressor::compress` (Regel 5 prüft
  darauf, ob die Dauern in uint32 passen).
- Die alten handgeschriebenen Tests (v2.0.0) wurden entfernt; die Spec-Fälle laufen über `specTest`, `runUnitTest` enthält nur Fälle
  ohne Spec-Gegenstück (u. a. die aus pcore_ts portierten Converter-/PcoreFile-/Inspector-Tests).
- Offen: Protobuf-Upgrade (eigenes Ticket), Erhöhung der Bibliotheksversion (nur auf Zuruf).

## Kontext

Die Spezifikation `preventicus/pcore` liegt jetzt in **v2.1.0** vor (Tag; Sibling-Checkout `../pcore` steht darauf), ebenso die Referenz-Implementierung `preventicus/pcore_ts` (`../pcore_ts`, `.pcore-version` = v2.1.0). Die C++-Implementierung soll funktionsgleich zu pcore_ts werden.

**Ist-Stand C++ (Branch FOR_138):**
- Generierter Code entspricht **v2.0.0** (keine `channel`-Felder an PPG/ACC); CMake holt die Spec per `FetchContent GIT_TAG main` → ungepinnt. `include/pcoreConfig.h` ist von Hand auf 2.0.0 gesetzt, das konfigurierte `pcoreConfig.h.in` (0.0.1) wird nie benutzt.
- Validierung nur fragmentarisch (in `DataCompressor::validate`, `DataDecompressor::validate`, `MetadataCompressor/Decompressor`): es fehlen u. a. strikt steigende Timestamps, uint32-Dauern, int64-Overflow, endliche Doubles, Sensortyp gesetzt, eindeutige Identifikation, PPG-Licht, erlaubte Sensorwerte, Überlappungsregel 6, Regel 7 allgemein.
- Bugs: Timezone off-by-one (`MetadataCompressor.cpp:43`, `MetadataDecompressor.cpp:43` lehnen −720/840 ab), Out-of-bounds-Write bei leerem Int-Container (`SensorDecompressor.cpp:67`, erreichbar durch frühes `return` in `DataDecompressor.cpp:91`), `PcoreInspector::getLastUnixTimestamp` (leerer Container, uint32-Overflow), falscher Sensor im Inspector-Example, `EmptyWithCompressorTest` vermutlich rot (Device wird immer angelegt).
- Tests (~119 gtests) sind handgeschrieben nach v2.0.0-Markdown; die 165 JSON-Spec-Fälle werden nicht genutzt. jsoncpp wird geholt, aber nie verwendet. README leer, keine CLAUDE.md.
- `tools/editor` (PcoreEditor/split) ist unfertig, nicht im Build, ohne TS-Gegenstück.

**Entscheidungen (mit dir geklärt):** Hybrid-API (C++-Modelle mit `std::variant/optional` behalten, Struktur wie TS: zentraler Inspector, Builder, PcoreFile mit Validierung, Converter) · Spec-Tests lesen die JSON-Dateien zur Laufzeit · PcoreEditor jetzt entfernen · Build moderat modernisieren (Protobuf 3.21.9 bleibt vorerst).

**Weitere Festlegungen:**
- `UnixTimestamp` wird `int64_t` (Spec verlangt vorzeichenbehaftete 64-Bit-Arithmetik; Spec-Fall `NegativeUnixTimestampTest` braucht negative Werte). Beim Dekomprimieren: `first_unix_timestamp_ms > INT64_MAX` bzw. Overflow des letzten Timestamps → `WrongValueException` (C++-spezifisch, analog zu den Safe-Integer-Checks in TS, mit Kommentar markiert).
- Alle Klassen in `namespace PCore`; Inspector, PcoreFile, Converter wandern in die Kernbibliothek (DataCompressor braucht den Inspector).
- Arbeit auf Branch `FOR_138`; Commits nur auf Zuruf, Präfix `FOR-138`.

## Reihenfolge der Schritte

Jede Phase endet mit grünem Build (`make unittest`); Abhängigkeiten: 0 → 1 → 2 → 3 → 4 → 5 → 6 → 7.

### Phase 0 – Doku & Aufräumen
1. **`CLAUDE.md`** (Englisch, wie in den Schwester-Repos): Zweck, Verhältnis zu `../pcore` (normativ, Tag aus `.pcore-version`) und `../pcore_ts` (Referenz), Build-/Test-Befehle, Architektur (Modelle → Compressor/Decompressor → Inspector-Gate → PcoreFile/Converter), Validierungsregeln mit `// Rule n`, Konventionen (clang-format, BSD-Header, Doxygen, Kommentare Englisch, `Pb`-Suffix, Namespace), C++-spezifische Abweichungen. Wird in Phase 7 aktualisiert.
2. **`docs/plan-pcore-2.1.0.md`**: dieser Plan ins Repo.
3. `tools/editor/` komplett entfernen (inkl. Tests/Util), Verweise in `tools/CMakeLists.txt` löschen.

### Phase 1 – Build-Basis & Spec-Pin
- `.pcore-version` (`v2.1.0`) anlegen; Root-`CMakeLists.txt` liest den Tag daraus für `FETCHCONTENT_DECLARE(pcore … GIT_TAG ${PCORE_SPEC_TAG})`.
- protoc-Ausgabe nach `${CMAKE_BINARY_DIR}/generated/pcore` statt in den Source-Baum; `generated/` aus Repo/Pfaden entfernen.
- `PcoreVersion.h` aus dem Tag generieren (`configure_file`, ersetzt das handgeschriebene `include/pcoreConfig.h` und `configure/pcoreConfig.h.in`), analog `pcoreVersion.ts`.
- jsoncpp und tote Variablen (`COMMON_INCLUDES`, `PROTO_ROOT`, …) entfernen; **nlohmann/json** per FetchContent (für Converter + Spec-Tests).
- Tools/Examples linken `libpcore_extern`, statt Quellen und `pcore.pb.cc` neu zu kompilieren; Source-Globs mit `GLOB_RECURSE`.
- Proto 2.1.0 generieren, Code kompilierbar halten (Oneof-Umbenennung `Light`→`light` betrifft nur `*_case()`, wird nicht genutzt) und `EmptyWithCompressorTest` grün machen → Baseline.

### Phase 2 – Spec-Testharness (vor der Implementierung, als Fortschrittsmesser)
- Neues Test-Executable `specTest` (`test/spec/`), Pfad zu `${pcore_SOURCE_DIR}/unittest` per Compile-Definition.
- Loader mit nlohmann/json (int64/uint64 exakt), parametrisierte gtests (`INSTANTIATE_TEST_SUITE_P`, Testname = Spec-`name`) je Operation: `compress_timestamps`, `decompress_timestamps`, `compress_/decompress_int_values`, `…_double_values`, `compress_data`, `decompress_data` (mit `expected` bzw. `expected_error` ∈ {`InvalidDataException`, `WrongValueException`, `null`}).
- Sensor-Eingaben: Kurzform `int_values`/`double_values` → Sensor mit gültigem, eindeutigem Typ (z. B. ECG channel i); Langform `sensors[]` → Typ-Teil über `google::protobuf::util::JsonStringToMessage` in die jeweilige Pb-Message parsen (deckt `wavelengthNm`, Enum-Namen, Defaults ab). Vergleich bei Data-Tests: gleiche Sensoren, gleiche Reihenfolge, Typ inkl. aller Felder, Werte, Timezone nur falls gelistet.
- Erwartung: anfangs viele rote Fälle; sie werden in Phase 3–5 grün.

### Phase 3 – Datenmodell auf 2.1.0
- `include/models/`: `Photoplethysmograph{Light light; Channel channel}` und `Accelerometer{type; channel}` um `channel` erweitern; `UnixTimestamp = int64_t`; `Data{std::optional<Metadata> metadata; UnixTimestamps timestamps; Sensors sensors}` (ungenutzte `CompressedTimestamps`-Variante und `models/CompressedTimestamps.h` entfernen); `Metadata.device` → `std::optional<Device>`, `pcoreVersion` optional.
- Header self-contained machen (fehlende Includes, kein `using namespace PCore;` auf globaler Ebene).
- `Exceptions.h`: `InvalidDataException(functionName, message)` (Parametername korrigieren), Format wie TS `"<function>: <message>"`.
- Sensor-/Metadata-(De)Kompressoren mappen `channel`; MetadataCompressor schreibt immer `PcoreVersion`, Device nur wenn gesetzt; MetadataDecompressor übernimmt Metadaten nur wenn vorhanden (wie `DataDecompressor.ts`).
- **Builder** (`include/builder/`): `DataBuilder`, `MetadataBuilder`, `SensorBuilder` mit denselben `with…`-Methoden wie TS (Default-Channel 0), `build()` liefert Kopie.

### Phase 4 – Algorithmen exakt nach Spec-Pseudocode
- `TimestampsCompressor::findSectionIdxs` / `compress` als Transliteration von `FindSectionIndices`/`CompressTimestamps` (Vorlage `../pcore_ts/src/compress/TimestampsCompressor.ts`), Arithmetik in `int64_t`.
- `TimestampsDecompressor` nach `DecompressTimestamps` (Summen in `int64_t`/`uint64_t`, `reserve`).
- Int-Deltas mit `__builtin_sub_overflow`/`__builtin_add_overflow`; Doubles unverändert. OOB-Bug in `SensorDecompressor` beseitigen.
- Ziel: Spec-Suites `compression*/decompression*Timestamps|Values` komplett grün.

### Phase 5 – Zentrale Validierung (Inspector als Gate)
- `PCore::Inspector` (Kernbibliothek, `include/tools/inspector/Inspector.h`): `validateDecompressed(const Data&)` und `validateCompressed(const DataPb&)` implementieren die 12 + 12 Regeln **in Spec-Reihenfolge**, je mit `// Rule n`, Vorlage `../pcore_ts/src/tools/inspector/Inspector.ts`.
- Overflow-sicher: Summe `sections_sizes` und Produkte in `uint64_t`/`__int128` bzw. mit Overflow-Builtins (Spec-Fälle `SectionsSizesSumOverflowTest`, `OverlappingSectionsOverflowTest`, `IntValueOverflowTest`); Regel 5 nutzt die Dauern aus `TimestampsCompressor`, damit die Formel nur einmal existiert.
- Sensor-Identifikation (Regel 10) über Schlüssel aus Typ + allen Feldern; Regeln 11/12 in beide Richtungen; Sensortyp/Eindeutigkeit nur beim Komprimieren (Legacy-Dateien).
- C++-spezifische Checks (markiert): `first_unix_timestamp_ms`/letzter Timestamp ≤ INT64_MAX.
- `DataCompressor::compress` / `DataDecompressor::decompress` rufen als Erstes die Validierung auf; verstreute Checks in Data-/Metadata-(De)Kompressoren entfernen.
- Eigene Tests für Regeln ohne Spec-Fall: NaN/±Inf (Regeln 7/9), C++-Grenzfälle.
- Ziel: `dataValidation.json`, `compressionData.json`, `decompressionData.json` grün → **alle 165 Spec-Fälle grün**.

### Phase 6 – Tools-Parität
- **Inspector-Getter** (`getFirstUnixTimestamp`, `getLastUnixTimestamp` in 64 Bit, `getNumberOfSections`, `getNumberOfElements`, `getSensorTypes`), bisherige `PcoreInspector`-Bugs beheben; `tools/inspector` → Kernbibliothek.
- **PcoreFile**: `writePcoreBinary(dataPb, path)` validiert; `readPcoreBinary(path, ReadPcoreBinaryOptions{.validate=true})` validiert nach dem Parsen; Dekodierfehler → `InvalidDataException`, Dateisystemfehler → `std::system_error`; `writePcoreJson`/`readPcoreJson`.
- **Converter + DataForm**: `convertToJson(dataPb, DataForm, indent)` / `convertFromJson(json)`. Compressed = protobuf-JSON (`MessageToJsonString`/`JsonStringToMessage`, `ignore_unknown_fields`); Decompressed = exakt das TS-Format (`timestamps`, `sensors[{valuesType, values, <typ>{…}}]`, Enum-Namen ohne Präfix, z. B. `"GREEN"`), per nlohmann/json; Formerkennung über `compressedTimestampsContainer`/`compressed_timestamps_container`; Fehler → `InvalidDataException`.
- Tests portieren aus `../pcore_ts/tests/tools/**`, `tests/builder/**` (gleiche Namen); bestehende handgeschriebene C++-Tests, die Spec-Fälle duplizieren, entfernen, übrige auf neue API migrieren.

### Phase 7 – Examples, Doku, CI
- Examples `file`, `inspector`, neu `converter` (analog `../pcore_ts/src/example/*`), gemeinsame `ExampleData`.
- `README.md` (Features, API-Tabelle, Build, Versionierung wie pcore_ts), `CLAUDE.md` aktualisieren, Doxygen für neue öffentliche Header.
- `.gitlab-ci.yml`: `specTest` mitlaufen lassen, Stray-Zeile entfernen; `make format` auf alle Quellen inkl. tools/examples.
- Interop-Check: C++ schreibt `.pcore` + compressed/decompressed JSON, pcore_ts liest sie (und umgekehrt).

### Später (eigenes Ticket)
- Protobuf-Upgrade (aktuelle Version mit Abseil bzw. `find_package(Protobuf)`).

## Kritische Dateien
- `CMakeLists.txt`, `src/CMakeLists.txt`, `test/CMakeLists.txt`, `examples/CMakeLists.txt` (`tools/CMakeLists.txt` ist mit Phase 6 entfallen)
- `include/models/*.h`, `include/Exceptions.h`, `include/ProtobufDefinitions.h`
- `src/compressor/*.cpp`, `src/decompressor/*.cpp` (v. a. `DataCompressor.cpp`, `DataDecompressor.cpp`, `SensorDecompressor.cpp`, `Metadata*.cpp`, `Timestamps*.cpp`)
- `tools/inspector/*`, `tools/file/*` → Kernbibliothek; neu: Converter, Builder, `test/spec/*`
- Vorlagen: `../pcore/README.md` (Pseudocode, Regeln), `../pcore/unittest/**/*.json`, `../pcore_ts/src/**` (v. a. `Inspector.ts`, `Converter.ts`, `JsonStructure.ts`, `PcoreFile.ts`, Builder)

## Verifikation
- `make unittest` (bzw. `cmake -S . -B build && cmake --build build -j && ctest --test-dir build --output-on-failure`): `runUnitTest` und `specTest` grün; `specTest` meldet 165 Spec-Fälle.
- `make format` erzeugt keinen Diff.
- Examples laufen (`build/bin/pcore_file_example`, …).
- Interop: von C++ geschriebene `.pcore`/JSON mit `../pcore_ts` (`PcoreFile.readPcoreBinary`, `Converter.convertFromJson`) lesen und umgekehrt; Ergebnis identisch.
