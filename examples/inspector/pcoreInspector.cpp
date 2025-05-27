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
#include "./../tools/inspector/PcoreInspector.h"

int main() {

  /*
   * Writing
   */

  // Build Data Object
  Data data;
  data.metadata.timezoneOffsetInMin = 300;
  data.metadata.device.name = "deviceName";
  data.metadata.device.manufacturer = "deviceManufacturer";
  data.metadata.device.id = "A123GBH";
  data.metadata.device.firmwareVersion = {1,3,2};

  data.timestamps = UnixTimestamps{1,2,3,4,5,6,7,8,9,10,20,30,40,50,60,70,80,90};

  Sensor sensorPpgWaveLength;
  Photoplethysmograph photoplethysmographWavelength;
  photoplethysmographWavelength.light = Wavelength{400};
  sensorPpgWaveLength.type = photoplethysmographWavelength;
  sensorPpgWaveLength.values = IntValues{1,2,3,4,5,6,7,8,9,-1,-2,-3,-4,-5,-6,-7,-8,-9};
  data.sensors.push_back(sensorPpgWaveLength);

  Sensor sensorPpgColorRed;
  Photoplethysmograph photoplethysmographColor;
  photoplethysmographColor.light = Color::Data_Sensor_Photoplethysmograph_Color_COLOR_RED;
  sensorPpgColorRed.type = photoplethysmographColor;
  sensorPpgColorRed.values = IntValues{9,8,7,6,5,4,3,2,1,9,1,8,2,7,3,6,4,5};
  data.sensors.push_back(sensorPpgColorRed);

  Sensor sensorAccX;
  Accelerometer accelerometerX;
  accelerometerX.type = AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_X_COORDINATE;
  sensorAccX.type = accelerometerX;
  sensorAccX.values = IntValues{0,0,0,0,10,0,0,0,10,10,0,0,0,0,0,0,-90,0};
  data.sensors.push_back(sensorPpgColorRed);

  Sensor sensorAccNorm;
  Accelerometer accelerometerNorm;
  accelerometerNorm.type = AccelerometerType::Data_Sensor_Accelerometer_Type_TYPE_EUCLIDEAN_DIFFERENCES_NORM;
  sensorAccNorm.type = accelerometerNorm;
  sensorAccNorm.values = DoubleValues{1.2,2.4,3,4.0,5.6,6.7,7.8,8.9,9.0,0,0,0,0,0,0,0,0,0};
  data.sensors.push_back(sensorAccNorm);

  // Compress Data Object into dataPb
  PCore::DataPb dataPb;
  PCore::DataCompressor::compress(&dataPb, data);

  // Inspect file
  std::cout << "NumberOfElements: " << PcoreInspector::getNumberOfElements(dataPb) << std::endl;
  std::cout << "NumberOfSections: " << PcoreInspector::getNumberOfSections(dataPb) << std::endl;
  std::cout << "FirstUnixTimestamp: " << PcoreInspector::getFirstUnixTimestamp(dataPb) << std::endl;
  std::cout << "LastUnixTimestamp: " << PcoreInspector::getLastUnixTimestamp(dataPb) << std::endl;
  
};