#pragma once
#ifdef ARDUINO

#include <FastLED.h>
#include <vector>
#include "LEDDriverInterface.h"

class LEDDriver : public LEDDriverInterface {
public:
  LEDDriver(std::vector<CRGB>& leds, int numStations, unsigned long animPeriodMs = 10000);

  void setFrame(const std::vector<LEDEntry>& stations,
                const std::vector<LEDEntry>& spacers) override;
  void tick() override;

private:
  std::vector<CRGB>& leds;
  std::vector<LEDEntry> frameStations;
  std::vector<LEDEntry> frameSpacers;
  int numStations;
  unsigned long animPeriodMs;
  unsigned long lastTickMs;
  float animProgress;
};

#endif
