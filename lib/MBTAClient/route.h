#pragma once
#include <string>
#include <vector>

struct Route {
  std::string line;
  std::string direction0;
  std::string direction1;
  std::vector<std::string> stopIds;
  std::vector<std::string> stopNames;
};
