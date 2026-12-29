#pragma once
#include <cstdint>
#include <vector>

struct LEDEntry {
  int index;
  uint8_t r, g, b;
  bool pulse;
};

class LEDDriverInterface {
public:
  virtual ~LEDDriverInterface() = default;
  virtual void setFrame(const std::vector<LEDEntry>& stations,
                        const std::vector<LEDEntry>& spacers) = 0;
  virtual void tick() = 0;
};
