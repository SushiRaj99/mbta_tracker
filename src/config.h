#pragma once
#include <string>
#include <vector>
#include <utility>

struct Config {
  std::pair<bool, std::string> redLine    = {false, "Red"};
  std::pair<bool, std::string> orangeLine = {true,  "Orange"};
  std::pair<bool, std::string> greenLineB = {false, "Green-B"};
  std::pair<bool, std::string> greenLineC = {false, "Green-C"};
  std::pair<bool, std::string> greenLineD = {false, "Green-D"};
  std::pair<bool, std::string> greenLineE = {false, "Green-E"};
  std::pair<bool, std::string> blueLine   = {false, "Blue"};
  std::pair<bool, std::string> mattapan   = {false, "Mattapan"};

  std::vector<std::pair<bool, std::string>> all() const {
    return {redLine, orangeLine, greenLineB, greenLineC,
            greenLineD, greenLineE, blueLine, mattapan};
  }
};
