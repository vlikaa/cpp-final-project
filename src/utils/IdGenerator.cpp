#include "IdGenerator.h"

#include <iomanip>
#include <iostream>
#include <random>

std::string IdGenerator::generate() {
  constexpr int saltBytes = 16;

  std::random_device rd;
  std::uniform_int_distribution<int> dist(0, 255);

  std::ostringstream oss;
  oss << std::hex << std::setfill('0');
  for (int i = 0; i < saltBytes; ++i) {
    oss << std::setw(2) << dist(rd);
  }

  return oss.str();
}
