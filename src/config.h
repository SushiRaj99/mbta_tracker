#pragma once
#include <cstdint>
#include <string>
#include <vector>

static constexpr unsigned long FETCH_INTERVAL_MS = 10000;
static constexpr int           NUM_SPACER_LEDS    = 1;

struct LineConfig {
  bool        enabled;
  std::string routeId;
  uint8_t     r, g, b;
  std::string startStop = "";
  std::string endStop   = "";
};

struct Config {
  LineConfig redLine    = {false, "Red",      255,   0,   0};
  LineConfig orangeLine = {true,  "Orange",   255, 100,   0, "Oak Grove", "Downtown Crossing"};
  LineConfig greenLineB = {false, "Green-B",    0, 200,   0};
  LineConfig greenLineC = {false, "Green-C",    0, 200,   0};
  LineConfig greenLineD = {false, "Green-D",    0, 200,   0};
  LineConfig greenLineE = {false, "Green-E",    0, 200,   0};
  LineConfig blueLine   = {false, "Blue",        0,   0, 255};
  LineConfig mattapan   = {false, "Mattapan",  255,   0,   0};

  std::vector<LineConfig> all() const {
    return {redLine, orangeLine, greenLineB, greenLineC,
            greenLineD, greenLineE, blueLine, mattapan};
  }
};
