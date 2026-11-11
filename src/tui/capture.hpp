#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace nova {
struct CaptureChoice {
  std::string name, source, format;
  std::uintptr_t window = 0;
  unsigned long process = 0;
  bool available() const;
};

// "microphone", "webcam", "window" and "screen" are user-selected targets.
std::vector<CaptureChoice> capture_choices(const std::string &kind);
} // namespace nova
