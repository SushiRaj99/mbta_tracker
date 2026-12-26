#include <Arduino.h>
#include <WiFi.h>
#include <FastLED.h>
#include <memory>
#include "mbta.h"
#include "LEDDriver.h"
#include "TrainToLED.h"
#include "config.h"


struct RouteDisplay {
  Route                      route;
  std::vector<CRGB>          leds0;
  std::vector<CRGB>          leds1;
  std::unique_ptr<LEDDriver> driver;
  TrainToLED                 mapper;
};

MBTAClient                mbta(MBTA_API_KEY);
Config                    config;
std::vector<RouteDisplay> displays;

static void registerStrips(int lineIdx, CRGB* leds0, CRGB* leds1, int n) {
  switch (lineIdx) {
    case 0: FastLED.addLeds<WS2812B,  6, GRB>(leds0, n); FastLED.addLeds<WS2812B,  7, GRB>(leds1, n); break;
    case 1: FastLED.addLeds<WS2812B,  4, GRB>(leds0, n); FastLED.addLeds<WS2812B,  5, GRB>(leds1, n); break;
    case 2: FastLED.addLeds<WS2812B,  8, GRB>(leds0, n); FastLED.addLeds<WS2812B,  9, GRB>(leds1, n); break;
    case 3: FastLED.addLeds<WS2812B, 10, GRB>(leds0, n); FastLED.addLeds<WS2812B, 11, GRB>(leds1, n); break;
    case 4: FastLED.addLeds<WS2812B, 12, GRB>(leds0, n); FastLED.addLeds<WS2812B, 13, GRB>(leds1, n); break;
    case 5: FastLED.addLeds<WS2812B, 14, GRB>(leds0, n); FastLED.addLeds<WS2812B, 15, GRB>(leds1, n); break;
    case 6: FastLED.addLeds<WS2812B, 16, GRB>(leds0, n); FastLED.addLeds<WS2812B, 17, GRB>(leds1, n); break;
    case 7: FastLED.addLeds<WS2812B, 18, GRB>(leds0, n); FastLED.addLeds<WS2812B, 21, GRB>(leds1, n); break;
  }
}

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.printf("WiFi connected: %s\n", WiFi.localIP().toString().c_str());
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  connectWiFi();

  auto lines = config.all();
  displays.reserve(lines.size());

  for (int i = 0; i < (int)lines.size(); i++) {
    auto& lc = lines[i];
    if (!lc.enabled) continue;

    Route route = mbta.fetchRoute(lc.routeId);
    if (route.stopIds.empty()) continue;

    Serial.printf("%s: %s → %s\n",
      route.line.c_str(), route.direction0.c_str(), route.direction1.c_str());

    int n = LEDDriver::numLeds(route.stopIds.size(), NUM_SPACER_LEDS);
    displays.push_back({route, std::vector<CRGB>(n), std::vector<CRGB>(n),
                         nullptr, TrainToLED(route, lc.r, lc.g, lc.b, NUM_SPACER_LEDS)});
    auto& d = displays.back();
    registerStrips(i, d.leds0.data(), d.leds1.data(), n);
    d.driver = std::make_unique<LEDDriver>(d.leds0, d.leds1);
  }

  FastLED.setBrightness(150);
}

unsigned long lastFetch = 0;

void loop() {
  unsigned long now = millis();

  if (now - lastFetch >= FETCH_INTERVAL_MS) {
    lastFetch = now;
    for (auto& d : displays) {
      auto trains = mbta.fetchTrains(d.route);
      Serial.printf("--- %s trains ---\n", d.route.line.c_str());
      for (auto& t : trains)
        Serial.printf("  %s | dir%d | %s | %s\n",
          t.label.c_str(), t.directionId, t.status.c_str(), t.stopName.c_str());
      d.driver->setFrame(d.mapper.buildStrip(trains, 0),
                         d.mapper.buildStrip(trains, 1));
    }
  }

  for (auto& d : displays)
    d.driver->tick();
}
