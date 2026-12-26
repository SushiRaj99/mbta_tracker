#pragma once
#ifdef ARDUINO

#include <FastLED.h>
#include <vector>
#include "LEDDriverInterface.h"

class LEDDriver : public LEDDriverInterface {
public:
  LEDDriver(std::vector<CRGB>& strip0, std::vector<CRGB>& strip1,
            unsigned long animPeriodMs = 10000);

  void setFrame(const std::vector<LEDEntry>& strip0,
                const std::vector<LEDEntry>& strip1) override;
  void tick() override;

  static int numLeds(int numStations, int numSpacerLeds = 1);
  static int stationLedIndex(int stationIdx, int numSpacerLeds = 1);

private:
  void render(std::vector<CRGB>& leds, const std::vector<LEDEntry>& entries);

  std::vector<CRGB>& strip0;
  std::vector<CRGB>& strip1;
  std::vector<LEDEntry> frame0;
  std::vector<LEDEntry> frame1;
  unsigned long animPeriodMs;
  unsigned long lastTickMs;
  float animProgress;
};

#endif
