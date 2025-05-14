//
// Created by Steve Merschel on 05.05.25.
//

#include <gtest/gtest.h>

#include "decompresser/PhotoplethysmographDecompressor.h"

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