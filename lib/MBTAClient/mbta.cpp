#ifdef ARDUINO
#include "mbta.h"
#include <Arduino.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <map>

static const char* MBTA_BASE_URL = "https://api-v3.mbta.com";

MBTAClient::MBTAClient(const std::string& apiKey) : _apiKey(apiKey) {}

std::string MBTAClient::buildApiUrl(const std::string& resource, const std::string& params) {
  std::string url = std::string(MBTA_BASE_URL) + "/" + resource;
  url += params.empty() ? "?" : "?" + params + "&";
  url += "api_key=" + _apiKey;
  return url;
}

std::string MBTAClient::queryAPI(const std::string& url) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.useHTTP10(true);
  http.begin(client, url.c_str());
  int code = http.GET();
  if (code != 200) {
    Serial.printf("HTTP error %d\n", code);
    http.end();
    return "";
  }
  std::string body = http.getString().c_str();
  http.end();
  return body;
}

Route MBTAClient::fetchRoute(const std::string& line) {
  Route route;
  route.line = line;

  std::string body = queryAPI(buildApiUrl("routes/" + line));
  if (body.empty()) return route;

  JsonDocument filter;
  filter["data"]["attributes"]["direction_destinations"][0] = true;
  filter["data"]["attributes"]["direction_destinations"][1] = true;

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, body, DeserializationOption::Filter(filter));
  if (err) {
    Serial.printf("Route JSON error: %s\n", err.c_str());
    return route;
  }

  route.direction0 = doc["data"]["attributes"]["direction_destinations"][0] | "";
  route.direction1 = doc["data"]["attributes"]["direction_destinations"][1] | "";
  return route;
}

std::vector<Train> MBTAClient::fetchTrains(const Route& route) {
  std::string body = queryAPI(buildApiUrl("vehicles", "filter[route]=" + route.line + "&include=stop"));
  if (body.empty()) return {};

  JsonDocument filter;
  filter["data"][0]["attributes"]["direction_id"] = true;
  filter["data"][0]["attributes"]["current_status"] = true;
  filter["data"][0]["attributes"]["label"] = true;
  filter["data"][0]["relationships"]["stop"]["data"]["id"] = true;
  filter["included"][0]["id"] = true;
  filter["included"][0]["attributes"]["name"] = true;

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, body, DeserializationOption::Filter(filter));
  if (err) {
    Serial.printf("JSON error: %s\n", err.c_str());
    return {};
  }

  return parseTrains(doc);
}

std::vector<Train> MBTAClient::parseTrains(JsonDocument& doc) {
  std::vector<Train> trains;

  std::map<std::string, std::string> stops;
  for (JsonObject stop : doc["included"].as<JsonArray>()) {
    stops[stop["id"] | ""] = stop["attributes"]["name"] | "";
  }

  for (JsonObject vehicle : doc["data"].as<JsonArray>()) {
    std::string stopId = vehicle["relationships"]["stop"]["data"]["id"] | "";
    Train t;
    t.label       = vehicle["attributes"]["label"] | "";
    t.directionId = vehicle["attributes"]["direction_id"];
    t.status      = vehicle["attributes"]["current_status"] | "";
    t.stopName    = stops.count(stopId) ? stops[stopId] : stopId;
    trains.push_back(t);
  }

  return trains;
}
#endif
