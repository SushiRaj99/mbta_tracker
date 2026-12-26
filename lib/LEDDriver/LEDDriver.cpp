#ifdef ARDUINO

#include "LEDDriver.h"
#include <Arduino.h>
#include <cmath>

LEDDriver::LEDDriver(std::vector<CRGB>& strip0, std::vector<CRGB>& strip1,
                     unsigned long animPeriodMs)
  : strip0(strip0), strip1(strip1),
    animPeriodMs(animPeriodMs), lastTickMs(0), animProgress(0.0f)
{}

int LEDDriver::numLeds(int numStations, int numSpacerLeds) {
  return numStations + (numStations - 1) * numSpacerLeds;
}

int LEDDriver::stationLedIndex(int stationIdx, int numSpacerLeds) {
  return stationIdx * (numSpacerLeds + 1);
}

void LEDDriver::setFrame(const std::vector<LEDEntry>& s0, const std::vector<LEDEntry>& s1) {
  frame0 = s0;
  frame1 = s1;
  animProgress = 0.0f;
  lastTickMs = millis();
}

void LEDDriver::tick() {
  unsigned long now = millis();
  animProgress += (float)(now - lastTickMs) / animPeriodMs;
  lastTickMs = now;
  if (animProgress >= 1.0f) animProgress -= 1.0f;

  fill_solid(strip0.data(), strip0.size(), CRGB::Black);
  fill_solid(strip1.data(), strip1.size(), CRGB::Black);
  render(strip0, frame0);
  render(strip1, frame1);
  FastLED.show();
}

void LEDDriver::render(std::vector<CRGB>& leds, const std::vector<LEDEntry>& entries) {
  uint8_t pulse = (uint8_t)(255.0f * (0.6f + 0.4f * sinf(animProgress * 2.0f * M_PI)));
  for (const auto& e : entries) {
    uint8_t br = e.pulse ? pulse : 255;
    leds[e.index] = CRGB(scale8(e.r, br), scale8(e.g, br), scale8(e.b, br));
  }
}

#endif
