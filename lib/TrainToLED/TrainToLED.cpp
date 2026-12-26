#include "TrainToLED.h"
#include <algorithm>

TrainToLED::TrainToLED(const Route& route, uint8_t r, uint8_t g, uint8_t b, int numSpacerLeds)
  : stopIds(route.stopIds), r(r), g(g), b(b), numSpacerLeds(numSpacerLeds)
{}

int TrainToLED::findStopIndex(const std::string& stopId) const {
  auto it = std::find(stopIds.begin(), stopIds.end(), stopId);
  if (it == stopIds.end()) return -1;
  return (int)std::distance(stopIds.begin(), it);
}

int TrainToLED::stationLedIndex(int stationIdx) const {
  return stationIdx * (numSpacerLeds + 1);
}

std::vector<LEDEntry> TrainToLED::buildStrip(const std::vector<Train>& trains,
                                              int directionId) const {
  bool ascending = (directionId == 0);
  std::vector<LEDEntry> out;

  for (const auto& t : trains) {
    if (t.directionId != directionId) continue;
    int idx = findStopIndex(t.stopId);
    if (idx < 0) continue;

    if (t.status == "STOPPED_AT" || t.status == "INCOMING_AT") {
      out.push_back({stationLedIndex(idx), r, g, b, false});

    } else if (t.status == "IN_TRANSIT_TO") {
      int from = ascending ? idx - 1 : idx + 1;
      if (from < 0 || from >= (int)stopIds.size()) continue;
      int first = stationLedIndex(std::min(idx, from)) + 1;
      for (int j = 0; j < numSpacerLeds; j++) {
        float prox = ascending ? (float)(j + 1) / numSpacerLeds
                               : (float)(numSpacerLeds - j) / numSpacerLeds;
        auto brightness = (uint8_t)(255.0f * prox);
        out.push_back({first + j, brightness, brightness, brightness, true});
      }
    }
  }
  return out;
}
