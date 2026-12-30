#pragma once
static constexpr const char* MBTA_API_BASE = "https://api-v3.mbta.com";

#include <ArduinoJson.h>
#include <map>
#include <string>
#include <vector>
#include "StreamParser.h"
#include "route.h"
#include "train.h"

class MBTAStreamInterface {
public:
  virtual ~MBTAStreamInterface() = default;
  virtual Route connect(const std::string& routeId) = 0;
  virtual bool isConnected() = 0;
  virtual bool poll(std::vector<Train>& out) = 0;
  virtual void disconnect() = 0;

protected:
  void processEvent(const StreamEvent& event, std::vector<Train>& out);
  void handleReset(const std::string& data);
  void handleUpdate(const std::string& data);
  void handleRemove(const std::string& data);
  Train parseVehicle(JsonObject v);
  void cacheStop(JsonObject item);

  StreamParser parser;
  std::map<std::string, Train> vehicles;
  std::map<std::string, std::string> stopParents;
  std::map<std::string, std::string> stopNames;
};
