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

#include <gtest/gtest.h>

#include "decompressor/PhotoplethysmographDecompressor.h"

TEST(PhotoplethysmographDecompressorTest, WavelengthTest) {

  PhotoplethysmographPb photoplethysmographPb;
  photoplethysmographPb.set_wavelength_nm(300);

  Photoplethysmograph photoplethysmograph;
  PhotoplethysmographDecompressor::decompress(photoplethysmograph, photoplethysmographPb);

  EXPECT_TRUE(photoplethysmographPb.has_wavelength_nm());
  EXPECT_EQ(photoplethysmographPb.wavelength_nm(), std::get<Wavelength>(*photoplethysmograph.light));

}

TEST(PhotoplethysmographDecompressorTest, ColorTest) {

  PhotoplethysmographPb photoplethysmographPb;
  photoplethysmographPb.set_color(Color::Data_Sensor_Photoplethysmograph_Color_COLOR_BLUE);

  Photoplethysmograph photoplethysmograph;
  PhotoplethysmographDecompressor::decompress(photoplethysmograph, photoplethysmographPb);

  EXPECT_TRUE(photoplethysmographPb.has_color());
  EXPECT_EQ(photoplethysmographPb.color(), std::get<Color>(*photoplethysmograph.light));
}