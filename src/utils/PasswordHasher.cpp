#include "PasswordHasher.h"

#include <iomanip>
#include <random>
#include <sstream>

#include "../third_party/picosha2.h"

std::string PasswordHasher::hash(const std::string &input, const std::string &salt) {
  return picosha2::hash256_hex_string(salt + input);
}

bool PasswordHasher::verify(const std::string &input, const std::string &salt, const std::string &hash) {
  return PasswordHasher::hash(input, salt) == hash;
}

std::string PasswordHasher::generateSalt() {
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
