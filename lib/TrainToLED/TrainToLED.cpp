#include "TrainToLED.h"
#include <algorithm>

TrainToLED::TrainToLED(const Route& route, uint8_t r, uint8_t g, uint8_t b, int numSpacerLeds)
  : stopIds(route.stopIds), r(r), g(g), b(b), numSpacerLeds(numSpacerLeds)
{}

int TrainToLED::findStopIndex(const std::string& stopId) const {
  auto it = std::find(stopIds.begin(), stopIds.end(), stopId);
  if (it == stopIds.end()) {
    return -1;
  }
  return (int)std::distance(stopIds.begin(), it);
}

std::vector<LEDEntry> TrainToLED::stationsFrame(const std::vector<Train>& trains,
                                                 int directionId) const {
  std::vector<LEDEntry> out;
  for (const auto& t : trains) {
    if (t.directionId != directionId) {
      continue;
    }
    if (t.status != "STOPPED_AT" && t.status != "INCOMING_AT") {
      continue;
    }
    int idx = findStopIndex(t.stopId);
    if (idx < 0) {
      continue;
    }
    out.push_back({idx, r, g, b, false});
  }
  return out;
}

std::vector<LEDEntry> TrainToLED::spacersFrame(const std::vector<Train>& trains,
                                                int directionId) const {
  bool ascending = (directionId == 0);
  std::vector<LEDEntry> out;
  for (const auto& t : trains) {
    if (t.directionId != directionId) {
      continue;
    }
    if (t.status != "IN_TRANSIT_TO") {
      continue;
    }
    int idx = findStopIndex(t.stopId);
    if (idx < 0) {
      continue;
    }
    int from = ascending ? idx - 1 : idx + 1;
    if (from < 0 || from >= (int)stopIds.size()) {
      continue;
    }
    int gapIdx = std::min(idx, from);
    int firstLed = gapIdx * numSpacerLeds;
    for (int j = 0; j < numSpacerLeds; j++) {
      float prox = ascending ? (float)(j + 1) / numSpacerLeds
                             : (float)(numSpacerLeds - j) / numSpacerLeds;
      auto bri = (uint8_t)(255.0f * prox);
      out.push_back({firstLed + j, bri, bri, bri, true});
    }
  }
  return out;
}
