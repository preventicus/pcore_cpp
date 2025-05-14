//
// Created by Steve Merschel on 30.04.25.
//

#include "decompresser/PhotoplethysmographDecompressor.h"

using namespace PCore;

void PhotoplethysmographDecompressor::decompress(Photoplethysmograph& photoplethysmograph, const PhotoplethysmographPb& photoplethysmographPb) {
  if (photoplethysmographPb.has_wavelength_nm()) {
    photoplethysmograph.light = photoplethysmographPb.wavelength_nm();
  }

  if (photoplethysmographPb.has_color()) {
    photoplethysmograph.light = photoplethysmographPb.color();
  }
}
