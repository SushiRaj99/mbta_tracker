#pragma once
#include <curl/curl.h>
#include <ArduinoJson.h>
#include <string>
#include "MBTAStreamInterface.h"

class MBTAStreamCurl : public MBTAStreamInterface {
public:
  explicit MBTAStreamCurl(const std::string& apiKey) : apiKey(apiKey) {}

  Route connect(const std::string& routeId) override {
    Route route = fetchRoute(routeId);

    vehicles.clear();
    parser.reset();

    CURL* curl = curl_easy_init();
    if (!curl) {
      return route;
    }

    std::string url = std::string(MBTA_API_BASE) + "/vehicles?filter[route]=" +
                      routeId + "&include=stop&api_key=" + apiKey;

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Accept: text/event-stream");

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, streamCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, this);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);

    curl_easy_perform(curl);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    connected = !vehicles.empty();
    return route;
  }

  bool isConnected() override {
    return connected;
  }

  bool poll(std::vector<Train>& out) override {
    if (vehicles.empty()) {
      return false;
    }
    out.clear();
    for (auto& kv : vehicles) {
      out.push_back(kv.second);
    }
    return true;
  }

  void disconnect() override {
    connected = false;
  }

private:
  static size_t streamCallback(char* ptr, size_t size, size_t nmemb, void* userdata) {
    MBTAStreamCurl* self = static_cast<MBTAStreamCurl*>(userdata);
    size_t bytes = size * nmemb;
    for (size_t i = 0; i < bytes; i++) {
      StreamEvent event;
      if (self->parser.feed(ptr[i], event)) {
        std::vector<Train> dummy;
        self->processEvent(event, dummy);
        return 0;
      }
    }
    return bytes;
  }

  static size_t restCallback(char* ptr, size_t size, size_t nmemb, void* userdata) {
    std::string* body = static_cast<std::string*>(userdata);
    body->append(ptr, size * nmemb);
    return size * nmemb;
  }

  std::string queryAPI(const std::string& path, const std::string& params = "") {
    std::string url = std::string(MBTA_API_BASE) + "/" + path + "?api_key=" + apiKey;
    if (!params.empty()) {
      url += "&" + params;
    }
    std::string body;
    CURL* curl = curl_easy_init();
    if (!curl) {
      return body;
    }
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, restCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &body);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    return body;
  }

  Route fetchRoute(const std::string& routeId) {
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

  std::string apiKey;
  bool connected = false;
};
