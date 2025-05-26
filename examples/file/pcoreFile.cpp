/*

Created by Steve Merschel 2025

Copyright © 2025 PREVENTICUS GmbH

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

#include "ProtoBufDefinitions.h"
#include "models/Data.h"
#include "compressor/DataCompressor.h"
#include "decompressor/DataDecompressor.h"
#include "./../tools/file/PcoreFile.h"

int main() {

  /*
   * Writing
   */

  // Build Data Object
  Data dataWrite;
  dataWrite.metadata.timezoneOffsetInMin = 300;
  dataWrite.metadata.device.name = "deviceName";
  dataWrite.metadata.device.manufacturer = "deviceManufacturer";
  dataWrite.metadata.device.id = "A123GBH";
  dataWrite.metadata.device.firmwareVersion = {1,3,2};

  dataWrite.timestamps = UnixTimestamps{1,2,3,4,5,6,7,8,9,10,20,30,40,50,60,70,80,90};

  Sensor sensorPpgWaveLength;
  Photoplethysmograph photoplethysmographWavelength;
  photoplethysmographWavelength.light = Wavelength{400};
  sensorPpgWaveLength.type = photoplethysmographWavelength;
  sensorPpgWaveLength.values = IntValues{1,2,3,4,5,6,7,8,9,-1,-2,-3,-4,-5,-6,-7,-8,-9};
  dataWrite.sensors.push_back(sensorPpgWaveLength);

  Sensor sensorPpgColorRed;
  Photoplethysmograph photoplethysmographColor;
  photoplethysmographColor.light = Color::Data_Sensor_Photoplethysmograph_Color_COLOR_RED;
  sensorPpgColorRed.type = photoplethysmographColor;
  sensorPpgColorRed.values = IntValues{9,8,7,6,5,4,3,2,1,9,1,8,2,7,3,6,4,5};
  dataWrite.sensors.push_back(sensorPpgColorRed);

  Sensor sensorAccX;
  Accelerometer accelerometerX;
  accelerometerX.type = AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_X_COORDINATE;
  sensorAccX.type = accelerometerX;
  sensorAccX.values = IntValues{0,0,0,0,10,0,0,0,10,10,0,0,0,0,0,0,-90,0};
  dataWrite.sensors.push_back(sensorPpgColorRed);

  Sensor sensorAccNorm;
  Accelerometer accelerometerNorm;
  accelerometerNorm.type = AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_EUCLIDEAN_DIFFERENCES_NORM;
  sensorAccNorm.type = accelerometerNorm;
  sensorAccNorm.values = DoubleValues{1.2,2.4,3,4.0,5.6,6.7,7.8,8.9,9.0,0,0,0,0,0,0,0,0,0};
  dataWrite.sensors.push_back(sensorAccNorm);

  // Compress Data Object into dataWritePb
  PCore::DataPb dataWritePb;
  PCore::DataCompressor::compress(&dataWritePb, dataWrite);

  // Write to file
  if (!PcoreFile::write(dataWritePb, "dataWrite.pcore")) {
    std::cerr << "Error during writing\n";
  }

  /*
   * Reading
   */

  // Read from file
  PCore::DataPb dataReadPb;
  if (!PcoreFile::read(dataReadPb, "dataWrite.pcore")) {
    std::cerr << "Error during reading\n";
  }

  // Decompress dataReadPb
  Data dataRead;
  DataDecompressor::decompress(dataRead, dataReadPb);

  std::cout << "Device:" << std::endl;
  std::cout << " -Name: " << dataRead.metadata.device.name << std::endl;
  std::cout << " -Manufacturer: " << dataRead.metadata.device.manufacturer << std::endl;
  std::cout << " -Id: " << dataRead.metadata.device.id << std::endl;
  std::cout << " -FirmwareVersion: " << std::endl;
  std::cout << "   -Major: " << dataRead.metadata.device.firmwareVersion.major << std::endl;
  std::cout << "   -Minor: " << dataRead.metadata.device.firmwareVersion.minor << std::endl;
  std::cout << "   -Patch: " << dataRead.metadata.device.firmwareVersion.patch << std::endl;

  std::cout << "TimeZoneOffSet: " << dataRead.metadata.timezoneOffsetInMin << std::endl;

  std::cout << "PcoreVersion:" << std::endl;
  std::cout << "  -Major:" << dataRead.metadata.pcoreVersion->major << std::endl;
  std::cout << "  -Minor:" << dataRead.metadata.pcoreVersion->minor << std::endl;
  std::cout << "  -Patch:" << dataRead.metadata.pcoreVersion->patch << std::endl;

  if (dataRead.timestampsHolds<UnixTimestamps>()) {
    const auto unixTimestamps = std::get<UnixTimestamps>(*dataRead.timestamps);
    std::cout << "Timestamps: [";
    for (size_t i = 0; i < unixTimestamps.size()-1; i++) {
      std::cout << unixTimestamps[i] << ",";
    }
    std::cout << unixTimestamps.back() << "]" << std::endl;
  }

  for (const auto& sensor : dataRead.sensors) {
    std::cout << "Sensor:" << std::endl;
    if (sensor.typeHolds<Photoplethysmograph>()) {
      std::cout << "  -Type: " << "Photoplethysmograph" << std::endl;
      const auto sensorType= std::get<Photoplethysmograph>(*sensor.type);
      if (sensorType.lightHolds<Wavelength>()) {
        std::cout << "     -Light: " << std::get<Wavelength>(*sensorType.light) << std::endl;
      }
      if (sensorType.lightHolds<Color>()) {
        std::cout << "     -Light: " << std::get<Color>(*sensorType.light) << std::endl;
      }
    }
    if (sensor.typeHolds<Accelerometer>()) {
      std::cout << "  -Type: " << "Accelerometer" << std::endl;
      const auto sensorType= std::get<Accelerometer>(*sensor.type);
      std::cout << "    -Type: " << sensorType.type << std::endl;
    }
    std::cout << "  -Values: [";
    if (sensor.valuesHolds<IntValues>()) {
      const auto values = std::get<IntValues>(*sensor.values);
      for (size_t i = 0; i < values.size()-1; i++) {
        std::cout << values[i] << ",";
      }
      std::cout << values.back();
    }
    if (sensor.valuesHolds<DoubleValues>()) {
      const auto values = std::get<DoubleValues>(*sensor.values);
      for (size_t i = 0; i < values.size()-1; i++) {
        std::cout << values[i] << ",";
      }
      std::cout << values.back();
    }
    std::cout << "]" << std::endl;
  }
};