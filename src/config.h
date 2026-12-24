#pragma once
#include <Arduino.h>
#include <vector>
#include <utility>

struct Config {
  std::pair<bool, String> redLine    = {false, "Red"};
  std::pair<bool, String> orangeLine = {true, "Orange"};
  std::pair<bool, String> greenLineB = {false, "Green-B"};
  std::pair<bool, String> greenLineC = {false, "Green-C"};
  std::pair<bool, String> greenLineD = {false, "Green-D"};
  std::pair<bool, String> greenLineE = {false, "Green-E"};
  std::pair<bool, String> blueLine   = {false, "Blue"};
  std::pair<bool, String> mattapan   = {false, "Mattapan"};

  std::vector<std::pair<bool, String>> all() const {
    return {redLine, orangeLine, greenLineB, greenLineC,
            greenLineD, greenLineE, blueLine, mattapan};
  }
};
