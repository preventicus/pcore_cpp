//
// Created by Steve Merschel on 30.04.25.
//

#include "serializers/PhotoplethysmographSerializer.h"

using namespace PCore;

void PhotoplethysmographSerializer::serialize(PhotoplethysmographPb* photoplethysmographPb, const Photoplethysmograph& photoplethysmograph) {
  if (photoplethysmograph.lightHolds<Wavelength>()) {
    photoplethysmographPb->set_wavelength_nm(std::get<Wavelength>(*photoplethysmograph.light));
  }

  if (photoplethysmograph.lightHolds<Color>()) {
    photoplethysmographPb->set_color(std::get<Color>(*photoplethysmograph.light));
  }
}
