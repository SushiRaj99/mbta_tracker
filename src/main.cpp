#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <map>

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

String httpGet(const String& url) {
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

void fetchTrains() {
  String body = httpGet(
    "https://api-v3.mbta.com/vehicles?filter[route]=Orange&include=stop&api_key=" + String(MBTA_API_KEY)
  );
  if (body.isEmpty()) return;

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
    return;
  }

  std::map<String, String> stops;
  for (JsonObject stop : doc["included"].as<JsonArray>()) {
    stops[stop["id"].as<String>()] = stop["attributes"]["name"].as<String>();
  }

  Serial.println("--- Orange Line trains ---");
  for (JsonObject vehicle : doc["data"].as<JsonArray>()) {
    int dir            = vehicle["attributes"]["direction_id"];
    const char* status = vehicle["attributes"]["current_status"];
    const char* label  = vehicle["attributes"]["label"];
    String stopId      = vehicle["relationships"]["stop"]["data"]["id"].as<String>();
    String name        = stops.count(stopId) ? stops[stopId] : stopId;
    Serial.printf("Train %s | %s | %s | %s\n",
      label, dir == 0 ? "-> Forest Hills" : "-> Oak Grove", status, name.c_str());
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  connectWiFi();
}

void loop() {
  fetchTrains();
  delay(10000);
}
