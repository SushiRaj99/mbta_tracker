#pragma once
#include "MBTAStreamInterface.h"

class StubMBTAStream : public MBTAStreamInterface {
public:
  Route connect(const std::string& routeId) override {
    connected = true;
    Route r;
    r.line = routeId;
    r.direction0 = "Direction0";
    r.direction1 = "Direction1";
    r.stopIds = {"stop-0", "stop-1", "stop-2"};
    return r;
  }

  bool isConnected() override { return connected; }

  bool poll(std::vector<Train>& out) override {
    if (pendingTrains.empty()) return false;
    out = pendingTrains;
    pendingTrains.clear();
    return true;
  }

  void disconnect() override { connected = false; }

  void setTrains(const std::vector<Train>& trains) { pendingTrains = trains; }
  void simulateDisconnect() { connected = false; }

private:
  bool connected = false;
  std::vector<Train> pendingTrains;
};
