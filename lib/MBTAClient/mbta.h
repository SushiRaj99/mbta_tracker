#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <vector>
#include "route.h"
#include "train.h"

class MBTAClient {
public:
    MBTAClient(const String& apiKey);
    Route fetchRoute(const String& line);
    std::vector<Train> fetchTrains(const Route& route);

private:
    String _apiKey;
    String buildApiUrl(const String& resource, const String& params = "");
    String queryAPI(const String& url);
    std::vector<Train> parseTrains(JsonDocument& doc);
};
