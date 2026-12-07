#ifndef FINANCE_TRACKER_USER_H
#define FINANCE_TRACKER_USER_H

#include <nlohmann/json.hpp>
#include <string>

#include "../enums/UserRole.h"

class User {
public:
  NLOHMANN_DEFINE_TYPE_INTRUSIVE(User, m_id, m_username, m_passwordHash, m_passwordSalt, m_role)

  User() = default;

  User(std::string id, std::string username, std::string passwordHash, std::string passwordSalt, UserRole role);

  void setId(std::string id);

  void setUsername(std::string username);

  void setPasswordHash(std::string passwordHash);

  void setPasswordSalt(std::string passwordHash);

  void setRole(UserRole role);

  [[nodiscard]] const std::string &getId() const;

  [[nodiscard]] const std::string &getUsername() const;

  [[nodiscard]] const std::string &getPasswordHash() const;

  [[nodiscard]] const std::string &getPasswordSalt() const;

  [[nodiscard]] UserRole getRole() const;

private:
  std::string m_id;
  std::string m_username;
  std::string m_passwordHash;
  std::string m_passwordSalt;
  UserRole m_role;
};


#endif
