#pragma once
#ifdef ARDUINO
#include <ArduinoJson.h>
#include <string>
#include <vector>
#include "MBTAClientInterface.h"
#include "route.h"
#include "train.h"

class MBTAClient : public MBTAClientInterface {
public:
  MBTAClient(const std::string& apiKey);
  Route fetchRoute(const std::string& line) override;
  std::vector<Train> fetchTrains(const Route& route) override;

private:
  std::string _apiKey;
  std::string buildApiUrl(const std::string& resource, const std::string& params = "");
  std::string queryAPI(const std::string& url);
  std::vector<Train> parseTrains(JsonDocument& doc);
};
#endif
