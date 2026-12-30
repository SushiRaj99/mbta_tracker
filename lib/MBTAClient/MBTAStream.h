#pragma once
#ifdef ARDUINO
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "MBTAStreamInterface.h"

class MBTAStream : public MBTAStreamInterface {
public:
  explicit MBTAStream(const std::string& apiKey);

  Route connect(const std::string& routeId) override;
  bool isConnected() override;
  bool poll(std::vector<Train>& out) override;
  void disconnect() override;

private:
  std::string queryAPI(const std::string& path, const std::string& params = "");
  Route fetchRoute(const std::string& routeId);

  WiFiClientSecure client;
  std::string apiKey;
};
#endif
