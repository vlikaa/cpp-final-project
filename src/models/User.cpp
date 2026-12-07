#include "User.h"

#include <utility>

User::User(std::string id, std::string username, std::string passwordHash, std::string passwordSalt,
           const UserRole role)
  : m_id(std::move(id)), m_username(std::move(username)), m_passwordHash(std::move(passwordHash)),
    m_passwordSalt(std::move(passwordSalt)), m_role(role) {
}

void User::setId(std::string id) {
  m_id = std::move(id);
}

void User::setUsername(std::string username) {
  m_username = std::move(username);
}

void User::setPasswordHash(std::string passwordHash) {
  m_passwordHash = std::move(passwordHash);
}

void User::setPasswordSalt(std::string passwordHash) {
  m_passwordSalt = std::move(passwordHash);
}

void User::setRole(const UserRole role) {
  m_role = role;
}

UserRole User::getRole() const {
  return m_role;
}

const std::string &User::getId() const {
  return m_id;
}

const std::string &User::getUsername() const {
  return m_username;
}

const std::string &User::getPasswordHash() const {
  return m_passwordHash;
}

const std::string &User::getPasswordSalt() const {
  return m_passwordSalt;
}
