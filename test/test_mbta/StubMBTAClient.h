#pragma once
#include "MBTAClientInterface.h"

class StubMBTAClient : public MBTAClientInterface {
public:
  Route fetchRoute(const std::string& line) override {
    Route r;
    r.line = line;
    r.direction0 = "Direction0";
    r.direction1 = "Direction1";
    r.stopIds = {"stop-0", "stop-1", "stop-2"};
    return r;
  }

  std::vector<Train> fetchTrains(const Route& route) override {
    std::vector<Train> trains;
    Train t;
    t.label = "0000";
    t.directionId = 0;
    t.status = "STOPPED_AT";
    t.stopId = "stop-1";
    t.stopName = "Test Stop";
    trains.push_back(t);
    return trains;
  }
};
