#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "LEDDriverInterface.h"
#include "route.h"
#include "train.h"

class TrainToLED {
public:
  TrainToLED(const Route& route, uint8_t r, uint8_t g, uint8_t b, int numSpacerLeds = 1);
  std::vector<LEDEntry> buildStrip(const std::vector<Train>& trains, int directionId) const;

private:
  int findStopIndex(const std::string& stopId) const;
  int stationLedIndex(int stationIdx) const;

  std::vector<std::string> stopIds;
  uint8_t r, g, b;
  int numSpacerLeds;
};
