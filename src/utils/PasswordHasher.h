#ifndef FINANCE_TRACKER_PASSWORDHASHER_H
#define FINANCE_TRACKER_PASSWORDHASHER_H


#include <string>

class PasswordHasher {
public:
  [[nodiscard]] static std::string hash(const std::string &input, const std::string &salt);

  [[nodiscard]] static bool verify(const std::string &input, const std::string &salt, const std::string &hash);

  [[nodiscard]] static std::string generateSalt();
};


#endif
