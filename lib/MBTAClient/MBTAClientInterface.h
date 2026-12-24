#pragma once
#include <string>
#include <vector>
#include "route.h"
#include "train.h"

class MBTAClientInterface {
public:
  virtual ~MBTAClientInterface() = default;
  virtual Route fetchRoute(const std::string& line) = 0;
  virtual std::vector<Train> fetchTrains(const Route& route) = 0;
};
