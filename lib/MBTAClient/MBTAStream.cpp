#ifdef ARDUINO
#include "MBTAStream.h"
#include <Arduino.h>
#include <WiFi.h>

static const char* HOST = "api-v3.mbta.com";
static const int   PORT = 443;


MBTAStream::MBTAStream(const std::string& apiKey) : apiKey(apiKey) {
  client.setInsecure();
}

std::string MBTAStream::queryAPI(const std::string& path, const std::string& params) {
  if (WiFi.status() != WL_CONNECTED) {
    return "";
  }
  std::string url = std::string(MBTA_API_BASE) + "/" + path + "?api_key=" + apiKey;
  if (!params.empty()) {
    url += "&" + params;
  }
  WiFiClientSecure httpClient;
  httpClient.setInsecure();
  httpClient.setTimeout(10);
  HTTPClient http;
  http.setTimeout(8000);
  http.setConnectTimeout(5000);
  http.begin(httpClient, url.c_str());
  int code = http.GET();
  if (code != 200) {
    http.end();
    return "";
  }
  std::string body = http.getString().c_str();
  http.end();
  return body;
}

Route MBTAStream::fetchRoute(const std::string& routeId) {
  Route route;
  route.line = routeId;

  std::string body = queryAPI("routes/" + routeId);
  if (!body.empty()) {
    JsonDocument filter;
    filter["data"]["attributes"]["direction_destinations"][0] = true;
    filter["data"]["attributes"]["direction_destinations"][1] = true;
    JsonDocument doc;
    if (deserializeJson(doc, body, DeserializationOption::Filter(filter)) == DeserializationError::Ok) {
      route.direction0 = doc["data"]["attributes"]["direction_destinations"][0] | "";
      route.direction1 = doc["data"]["attributes"]["direction_destinations"][1] | "";
    }
  }

  std::string stopBody = queryAPI("stops", "filter[route]=" + routeId + "&direction_id=0");
  if (!stopBody.empty()) {
    JsonDocument stopFilter;
    stopFilter["data"][0]["id"] = true;
    stopFilter["data"][0]["attributes"]["name"] = true;
    JsonDocument stopDoc;
    deserializeJson(stopDoc, stopBody, DeserializationOption::Filter(stopFilter));
    for (JsonObject stop : stopDoc["data"].as<JsonArray>()) {
      std::string id = stop["id"] | "";
      if (!id.empty()) {
        route.stopIds.push_back(id);
        route.stopNames.push_back(stop["attributes"]["name"] | "");
      }
    }
  }

  return route;
}

Route MBTAStream::connect(const std::string& routeId) {
  Route route = fetchRoute(routeId);

  vehicles.clear();
  parser.reset();

  client.setTimeout(10);
  if (!client.connect(HOST, PORT)) {
    Serial.println("Stream: connection failed");
    return route;
  }

  std::string path = "/vehicles?filter[route]=" + routeId +
                     "&include=stop&api_key=" + apiKey;
  client.printf("GET %s HTTP/1.1\r\n", path.c_str());
  client.printf("Host: %s\r\n", HOST);
  client.print("Accept: text/event-stream\r\n");
  client.print("Cache-Control: no-cache\r\n");
  client.print("Connection: keep-alive\r\n\r\n");

  bool chunked = false;
  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line.length() > 0 && line[line.length() - 1] == '\r') {
      line.remove(line.length() - 1);
    }
    if (line.isEmpty()) {
      break;
    }
    String lower = line;
    lower.toLowerCase();
    if (lower.indexOf("transfer-encoding") >= 0 && lower.indexOf("chunked") >= 0) {
      chunked = true;
    }
  }
  parser.setChunked(chunked);

  Serial.printf("Stream: connected (chunked=%d)\n", chunked);
  return route;
}

bool MBTAStream::isConnected() {
  return client.connected();
}

void MBTAStream::disconnect() {
  client.stop();
}

bool MBTAStream::poll(std::vector<Train>& out) {
  bool changed = false;
  StreamEvent event;
  while (client.available()) {
    if (parser.feed(client.read(), event)) {
      processEvent(event, out);
      changed = true;
    }
  }
  return changed;
}
#endif
