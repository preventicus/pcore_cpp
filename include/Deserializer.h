///*
//
//Created by Steve Merschel 2025
//
//Copyright © 2025 PREVENTICUS GmbH
//
//Redistribution and use in source and binary forms, with or without modification,
//are permitted provided that the following conditions are met:
//
//1. Redistributions of source code must retain the above copyright notice,
//   this list of conditions and the following disclaimer.
//
//2. Redistributions in binary form must reproduce the above copyright notice,
//   this list of conditions and the following disclaimer in the documentation
//   and/or other materials provided with the distribution.
//
//3. Neither the name of the copyright holder nor the names of its contributors
//   may be used to endorse or promote products derived from this software without
//   specific prior written permission.
//
//THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
//ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
//WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
//DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
//ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
//(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
//LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
//ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
//(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
//SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//
//*/
//
//#ifndef PCORE_CPP_DESERIALIZER_H
//#define PCORE_CPP_DESERIALIZER_H
//
//#include "interfaces/Deserializable.h"
//
//#include "models/Metadata.h"
//#include "models/SectionIdxs.h"
//#include "models/Sensors.h"
//#include "models/UnixTimestamp.h"
//namespace PCore {
//
//  /**
//   * @brief Deserializer class for deserializing DataPb objects.
//   *
//   * This class provides functions to deserialize DataPb objects into Data objects.
//   */
//  class Deserializer final : public Deserializable {
//   public:
//    /**
//     * @brief Deserialize the given DataPb object into a Data object.
//     *
//     * This function deserializes the given DataPb object and returns a Data object.
//     *
//     * @param dataPb The DataPb object to deserialize.
//     * @param dataForm The form of data to deserialize.
//     * @return The deserialized Data object.
//     */
//    [[nodiscard]] Data deserialize(const DataPb& dataPb, DataForm dataForm) const final;
//
//   private:
//    /**
//     * @brief Deserialize the given MetadataPb object into a Metadata object.
//     *
//     * This function deserializes the given MetadataPb object and returns a Metadata object.
//     *
//     * @param headerPb The MetadataPb object to deserialize.
//     * @return The deserialized Metadata object.
//     */
//    [[nodiscard]] static Metadata deserialize(const MetadataPb& headerPb) noexcept;
//
//    /**
//     * @brief Deserialize the given VersionPb object into a Version object.
//     *
//     * This function deserializes the given VersionPb object and returns a Version object.
//     *
//     * @param versionPb The VersionPb object to deserialize.
//     * @return The deserialized Version object.
//     */
//    [[nodiscard]] static Version deserialize(const VersionPb& versionPb) noexcept;
//
//    /**
//     * @brief Deserialize the given BodyPb object into a Body object.
//     *
//     * This function deserializes the given BodyPb object and returns a Body object.
//     *
//     * @param bodyPb The BodyPb object to deserialize.
//     * @param dataForm The form of data to deserialize.
//     * @return The deserialized Body object.
//     */
//    [[nodiscard]] static Body deserialize(const BodyPb& bodyPb, DataForm dataForm);
//
//    /**
//     * @brief Deserialize the given SensorPb object into a Sensor object.
//     *
//     * This function deserializes the given SensorPb object and returns a Sensor object.
//     *
//     * @param sensorPb The SensorPb object to deserialize.
//     * @param dataForm The form of data to deserialize.
//     * @return The deserialized Sensor object.
//     */
//    [[nodiscard]] static Sensor deserialize(const SensorPb& sensorPb, DataForm dataForm);
//
//    /**
//     * @brief Deserialize the given CompressedTimestampsContainerPb object into a CompressedTimestamps object.
//     *
//     * This function deserializes the given CompressedTimestampsContainerPb object and returns a CompressedTimestamps object.
//     *
//     * @param compressedTimestampsContainerPb The CompressedTimestampsContainerPb object to deserialize.
//     * @return The deserialized CompressedTimestamps object.
//     */
//    [[nodiscard]] static CompressedTimestamps deserializeToCompressedTimestamps(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept;
//
//    /**
//     * @brief Deserialize the given UnixTimestampsPb object into a CompressedTimestamps object.
//     *
//     * This function deserializes the given UnixTimestampsPb object and returns a CompressedTimestamps object.
//     *
//     * @param unixTimestampsInMsPb The UnixTimestampsPb object to deserialize.
//     * @return The deserialized CompressedTimestamps object.
//     */
//    [[nodiscard]] static CompressedTimestamps deserializeToCompressedTimestamps(const UnixTimestampsPb& unixTimestampsInMsPb) noexcept;
//
//    /**
//     * @brief Deserializes compressed Timestamps from a protobuf container and converts them into uncompressed Timestamps.
//     *
//     * @param compressedTimestampsContainerPb A const reference to the protobuf container holding the compressed Timestamps.
//     *
//     * @return UnixTimestamps of uncompressed Timestamps.
//     */
//    [[nodiscard]] static UnixTimestamps deserializeToUncompressedTimestamps(const CompressedTimestampsContainerPb& compressedTimestampsContainerPb) noexcept;
//
//    /**
//     * @brief Deserialize the given PhotoplethysmographPb object into a Photoplethysmograph object.
//     *
//     * This function deserializes the given PhotoplethysmographPb object into a Photoplethysmograph object.
//     *
//     * @param photoplethysmographPb The PhotoplethysmographPb object to deserialize.
//     * @param dataForm The form of data to deserialize.
//     * @return The deserialized Photoplethysmograph object.
//     */
//    [[nodiscard]] static Photoplethysmograph deserialize(const PhotoplethysmographPb& photoplethysmographPb, DataForm dataForm);
//
//    /**
//     * @brief Deserializes an AccelerometerPb object into an Accelerometer object.
//     *
//     * This function takes an AccelerometerPb object and deserializes it into an Accelerometer object.
//     *
//     * @param accelerometerPb The AccelerometerPb object to be deserialized.
//     * @param dataForm The form of data to be deserialized (uncompressed or compressed).
//     * @return The deserialized Accelerometer object.
//     */
//    [[nodiscard]] static Accelerometer deserialize(const AccelerometerPb& accelerometerPb, DataForm dataForm);
//
//    /**
//     * @brief Deserialize compressed values from a protobuf message into uncompressed values.
//     *
//     * This static function deserializes the given CompressedValuesPb object and returns the corresponding uncompressed values.
//     *
//     * @param compressedValuesPb The CompressedValuesPb object to deserialize.
//     * @return The deserialized uncompressed values.
//     */
//    [[nodiscard]] static UncompressedValues deserializeToUncompressedValues(const CompressedValuesPb& compressedValuesPb) noexcept;
//
//    /**
//     * @brief Deserialize the given UncompressedValuesPb message to compressed values.
//     *
//     * This static function deserializes the given UncompressedValuesPb object and return the corresponding compressed values.
//     *
//     * @param uncompressedValuesPb The UncompressedValuesPb message to be deserialized.
//     * @return The deserialized compressed values.
//     */
//    [[nodiscard]] static Values deserializeToCompressedValues(const UncompressedValuesPb& uncompressedValuesPb);
//
//    /**
//     * @brief Converts a protobuf message to a vector of objects.
//     *
//     * This function converts the provided protobuf message (valuesPb) and any additional arguments passed to it
//     * into a vector of objects of type T, and returns the vector.
//     *
//     * @tparam T The type of objects in the vector.
//     * @tparam P The type of the protobuf message.
//     * @tparam Args Additional argument types.
//     * @param valuesPb The protobuf message to convert.
//     * @param args Additional arguments.
//     * @return The vector of converted objects.
//     */
//    // todo Args, move to header
//    template <typename T, typename P, typename... Args>
//    [[nodiscard]] static std::vector<T> protobufToVector(const P& valuesPb, const Args&... args);
//
//    /**
//     * @brief Finds the section indexes in the given UnixTimestampsPb object.
//     *
//     * This function finds the section indexes in the given UnixTimestampsPb object and returns them as a SectionIdxsPB object.
//     *
//     * @param unixTimestampsInMsPb The UnixTimestampsPb object to find section indexes for.
//     * @return A SectionIdxsPB object containing the section indexes.
//     */
//    [[nodiscard]] static SectionIdxsPb findSectionIdxs(const UnixTimestampsPb& unixTimestampsInMsPb) noexcept;
//  };
//}  // namespace PCore
//
//#endif  // PCORE_CPP_DESERIALIZER_H
