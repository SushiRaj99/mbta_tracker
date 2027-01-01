#ifdef ARDUINO

#include "LEDDriver.h"
#include <Arduino.h>
#include <cmath>

LEDDriver::LEDDriver(std::vector<CRGB>& leds, int numStations, unsigned long animPeriodMs)
  : leds(leds), numStations(numStations),
    animPeriodMs(animPeriodMs), lastTickMs(0), animProgress(0.0f)
{}

void LEDDriver::setFrame(const std::vector<LEDEntry>& stations,
                         const std::vector<LEDEntry>& spacers) {
  frameStations = stations;
  frameSpacers  = spacers;
  animProgress = 0.0f;
  lastTickMs = millis();
}

void LEDDriver::tick() {
  unsigned long now = millis();
  animProgress += (float)(now - lastTickMs) / animPeriodMs;
  lastTickMs = now;
  if (animProgress >= 1.0f) {
    animProgress -= 1.0f;
  }

  uint8_t pulse = (uint8_t)(255.0f * (0.6f + 0.4f * sinf(animProgress * 2.0f * M_PI)));

  fill_solid(leds.data(), leds.size(), CRGB::Black);

  for (const auto& e : frameStations) {
    uint8_t br = e.pulse ? pulse : 255;
    leds[(numStations - 1) - e.index] = CRGB(scale8(e.r, br), scale8(e.g, br), scale8(e.b, br));
  }
  for (const auto& e : frameSpacers) {
    uint8_t br = e.pulse ? pulse : 255;
    leds[numStations + e.index] = CRGB(scale8(e.r, br), scale8(e.g, br), scale8(e.b, br));
  }
}

#endif
