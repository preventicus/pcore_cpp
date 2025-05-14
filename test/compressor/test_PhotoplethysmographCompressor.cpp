//
// Created by Steve Merschel on 05.05.25.
//

#include <gtest/gtest.h>

#include "serializers/PhotoplethysmographSerializer.h"

TEST(PhotoplethysmographCompressorTest, WavelengthTest) {
  Photoplethysmograph photoplethysmograph;
  photoplethysmograph.light = Wavelength{300};
  PhotoplethysmographPb photoplethysmographPb;
  PhotoplethysmographSerializer::serialize(&photoplethysmographPb, photoplethysmograph);
  EXPECT_TRUE(photoplethysmographPb.has_wavelength_nm());
  EXPECT_EQ(photoplethysmographPb.wavelength_nm(), std::get<Wavelength>(*photoplethysmograph.light));
}

TEST(PhotoplethysmographCompressorTest, ColorTest) {
  Photoplethysmograph photoplethysmograph;
  photoplethysmograph.light = Color::Data_Sensor_Photoplethysmograph_Color_COLOR_BLUE;
  PhotoplethysmographPb photoplethysmographPb;
  PhotoplethysmographSerializer::serialize(&photoplethysmographPb, photoplethysmograph);
  EXPECT_TRUE(photoplethysmographPb.has_color());
  EXPECT_EQ(photoplethysmographPb.color(), std::get<Color>(*photoplethysmograph.light));
}