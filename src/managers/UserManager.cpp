#include "UserManager.h"

#include "../exceptions/UserAlreadyExistsException.h"
#include "../exceptions/IdAlreadyExistsException.h"

UserManager::UserManager(std::vector<User> users) : m_users(std::move(users)) {
}

void UserManager::add(const User &user) {
  for (const auto &u: m_users) {
    if (u.getId() == user.getId()) {
      throw IdAlreadyExistsException();
    }

    if (u.getUsername() == user.getUsername()) {
      throw UserAlreadyExistsException();
    }
  }

  m_users.push_back(user);
}

const User *UserManager::getById(const std::string &id) const {
  for (const auto &u: m_users) {
    if (u.getId() == id) {
      return &u;
    }
  }
  return nullptr;
}

const User *UserManager::getByUsername(const std::string &username) const {
  for (const auto &u: m_users) {
    if (u.getUsername() == username) {
      return &u;
    }
  }
  return nullptr;
}

const std::vector<User> &UserManager::getAll() const {
  return m_users;
}

bool UserManager::updateById(const std::string &id, const User &user) {
  for (auto &u: m_users) {
    if (u.getId() == id) {
      u.setUsername(user.getUsername());
      u.setPasswordHash(user.getPasswordHash());
      return true;
    }
  }
  return false;
}

bool UserManager::removeById(const std::string &id) {
  for (auto it = m_users.begin(); it != m_users.end(); ++it) {
    if (it->getId() == id) {
      m_users.erase(it);
      return true;
    }
  }
  return false;
}
