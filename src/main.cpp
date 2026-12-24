#include <Arduino.h>
#include <WiFi.h>
#include "mbta.h"
#include "config.h"

MBTAClient mbta(MBTA_API_KEY);

Config config;
std::vector<Route> activeRoutes;

std::vector<Route> fetchActiveRoutes(const Config& cfg) {
  std::vector<Route> routes;
  for (auto& [enabled, line] : cfg.all()) {
    if (enabled) routes.push_back(mbta.fetchRoute(line));
  }
  return routes;
}

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  connectWiFi();

  activeRoutes = fetchActiveRoutes(config);
  for (auto& route : activeRoutes) {
    Serial.printf("Tracking: %s | dir0: %s | dir1: %s\n",
      route.line.c_str(), route.direction0.c_str(), route.direction1.c_str());
  }
}

void loop() {
  for (auto& route : activeRoutes) {
    auto trains = mbta.fetchTrains(route);
    Serial.printf("--- %s trains ---\n", route.line.c_str());
    for (auto& train : trains) {
      Serial.printf("Train %s | -> %s | %s | %s\n",
        train.label.c_str(),
        train.directionId == 0 ? route.direction0.c_str() : route.direction1.c_str(),
        train.status.c_str(),
        train.stopName.c_str());
    }
  }
  delay(10000);
}
