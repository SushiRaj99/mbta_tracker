#include <Arduino.h>
#include <WiFi.h>
#include <FastLED.h>
#include <memory>
#include <algorithm>
#include "MBTAStream.h"
#include "LEDDriver.h"
#include "TrainToLED.h"
#include "config.h"

struct RouteDisplay {
  Route                        route;
  std::vector<CRGB>            dir0, dir1;
  std::unique_ptr<LEDDriver>   driver0, driver1;
  std::unique_ptr<MBTAStream>  stream;
  TrainToLED                   mapper;
};

Config config;
std::vector<RouteDisplay> displays;

static void registerStrips(int lineIdx, CRGB* dir0, CRGB* dir1, int n) {
  switch (lineIdx) {
    case 0: FastLED.addLeds<WS2812B,  6, GRB>(dir0, n); FastLED.addLeds<WS2812B,  7, GRB>(dir1, n); break;
    case 1: FastLED.addLeds<WS2812B,  4, GRB>(dir0, n); FastLED.addLeds<WS2812B,  5, GRB>(dir1, n); break;
    case 2: FastLED.addLeds<WS2812B,  8, GRB>(dir0, n); FastLED.addLeds<WS2812B,  9, GRB>(dir1, n); break;
    case 3: FastLED.addLeds<WS2812B, 10, GRB>(dir0, n); FastLED.addLeds<WS2812B, 11, GRB>(dir1, n); break;
    case 4: FastLED.addLeds<WS2812B, 12, GRB>(dir0, n); FastLED.addLeds<WS2812B, 13, GRB>(dir1, n); break;
    case 5: FastLED.addLeds<WS2812B, 14, GRB>(dir0, n); FastLED.addLeds<WS2812B, 15, GRB>(dir1, n); break;
    case 6: FastLED.addLeds<WS2812B, 16, GRB>(dir0, n); FastLED.addLeds<WS2812B, 17, GRB>(dir1, n); break;
    case 7: FastLED.addLeds<WS2812B, 18, GRB>(dir0, n); FastLED.addLeds<WS2812B, 21, GRB>(dir1, n); break;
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

    auto stream = std::make_unique<MBTAStream>(MBTA_API_KEY);
    Route route = stream->connect(lc.routeId);
    if (route.stopIds.empty()) continue;

    auto& names = route.stopNames;
    auto& ids   = route.stopIds;
    if (!lc.startStop.empty()) {
      auto it = std::find(names.begin(), names.end(), lc.startStop);
      if (it != names.end()) {
        int idx = (int)std::distance(names.begin(), it);
        names.erase(names.begin(), names.begin() + idx);
        ids.erase(ids.begin(), ids.begin() + idx);
      }
    }
    if (!lc.endStop.empty()) {
      auto it = std::find(names.begin(), names.end(), lc.endStop);
      if (it != names.end()) {
        int idx = (int)std::distance(names.begin(), it);
        names.erase(names.begin() + idx + 1, names.end());
        ids.erase(ids.begin() + idx + 1, ids.end());
      }
    }

    Serial.printf("%s: %s → %s\n",
      route.line.c_str(), route.direction0.c_str(), route.direction1.c_str());

    int nSta   = (int)route.stopIds.size();
    int nTotal = nSta + (nSta - 1) * NUM_SPACER_LEDS;

    displays.push_back({route,
                        std::vector<CRGB>(nTotal), std::vector<CRGB>(nTotal),
                        nullptr, nullptr, nullptr,
                        TrainToLED(route, lc.r, lc.g, lc.b, NUM_SPACER_LEDS)});
    auto& d = displays.back();
    registerStrips(i, d.dir0.data(), d.dir1.data(), nTotal);
    d.driver0 = std::make_unique<LEDDriver>(d.dir0, nSta);
    d.driver1 = std::make_unique<LEDDriver>(d.dir1, nSta);
    d.stream  = std::move(stream);
  }

  FastLED.setBrightness(150);
}

void loop() {
  for (auto& d : displays) {
    if (!d.stream->isConnected()) {
      Serial.printf("Reconnecting %s stream...\n", d.route.line.c_str());
      d.stream->connect(d.route.line);
    }

    std::vector<Train> trains;
    if (d.stream->poll(trains)) {
      Serial.printf("--- %s trains ---\n", d.route.line.c_str());
      for (auto& t : trains)
        Serial.printf("  %s | dir%d | %s | %s\n",
          t.label.c_str(), t.directionId, t.status.c_str(), t.stopName.c_str());
      d.driver0->setFrame(d.mapper.stationsFrame(trains, 0), d.mapper.spacersFrame(trains, 0));
      d.driver1->setFrame(d.mapper.stationsFrame(trains, 1), d.mapper.spacersFrame(trains, 1));
      FastLED.show();
    }
  }

  for (auto& d : displays) {
    d.driver0->tick();
    d.driver1->tick();
  }
  yield();
}
