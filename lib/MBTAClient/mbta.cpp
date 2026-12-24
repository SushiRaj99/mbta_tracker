#include "mbta.h"
#include <Arduino.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <map>

static const char* MBTA_BASE_URL = "https://api-v3.mbta.com";

MBTAClient::MBTAClient(const String& apiKey) : _apiKey(apiKey) {}

String MBTAClient::buildApiUrl(const String& resource, const String& params) {
  String url = String(MBTA_BASE_URL) + "/" + resource;
  url += params.isEmpty() ? "?" : "?" + params + "&";
  url += "api_key=" + _apiKey;
  return url;
}

String MBTAClient::queryAPI(const String& url) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.useHTTP10(true);
  http.begin(client, url);
  int code = http.GET();
  if (code != 200) {
    Serial.printf("HTTP error %d\n", code);
    http.end();
    return "";
  }
  String body = http.getString();
  http.end();
  return body;
}

Route MBTAClient::fetchRoute(const String& line) {
  Route route;
  route.line = line;

  String body = queryAPI(buildApiUrl("routes/" + line));
  if (body.isEmpty()) return route;

  JsonDocument filter;
  filter["data"]["attributes"]["direction_destinations"][0] = true;
  filter["data"]["attributes"]["direction_destinations"][1] = true;

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, body, DeserializationOption::Filter(filter));
  if (err) {
    Serial.printf("Route JSON error: %s\n", err.c_str());
    return route;
  }

  route.direction0 = doc["data"]["attributes"]["direction_destinations"][0].as<String>();
  route.direction1 = doc["data"]["attributes"]["direction_destinations"][1].as<String>();
  return route;
}

std::vector<Train> MBTAClient::fetchTrains(const Route& route) {
  std::vector<Train> trains;

  String body = queryAPI(buildApiUrl("vehicles", "filter[route]=" + route.line + "&include=stop"));
  if (body.isEmpty()) return trains;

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
    return trains;
  }

  return parseTrains(doc);
}

std::vector<Train> MBTAClient::parseTrains(JsonDocument& doc) {
  std::vector<Train> trains;

  std::map<String, String> stops;
  for (JsonObject stop : doc["included"].as<JsonArray>()) {
    stops[stop["id"].as<String>()] = stop["attributes"]["name"].as<String>();
  }

  for (JsonObject vehicle : doc["data"].as<JsonArray>()) {
    String stopId = vehicle["relationships"]["stop"]["data"]["id"].as<String>();
    Train t;
    t.label       = vehicle["attributes"]["label"].as<String>();
    t.directionId = vehicle["attributes"]["direction_id"];
    t.status      = vehicle["attributes"]["current_status"].as<String>();
    t.stopName    = stops.count(stopId) ? stops[stopId] : stopId;
    trains.push_back(t);
  }

  return trains;
}
