#pragma once
#include <vector>
#include "MBTAClientInterface.h"
#include "config.h"
#include "route.h"

inline std::vector<Route> fetchActiveRoutes(MBTAClientInterface& client, const Config& cfg) {
  std::vector<Route> routes;
  for (auto& lc : cfg.all()) {
    if (lc.enabled) routes.push_back(client.fetchRoute(lc.routeId));
  }
  return routes;
}
