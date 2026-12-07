#include "AuthService.h"

#include "../utils/FileStorage.h"
#include "../utils/IdGenerator.h"
#include "../utils/PasswordHasher.h"

AuthService::AuthService(UserManager &userManager) : m_userManager(userManager) {}

void AuthService::registerUser(const std::string &username, const std::string &password) const {
  auto salt = PasswordHasher::generateSalt();
  auto hash = PasswordHasher::hash(password, salt);

  const User user(IdGenerator::generate(), username, std::move(hash), std::move(salt), UserRole::User);
  m_userManager.add(user);

  FileStorage::save("../data/users.json", m_userManager.getAll());
}

bool AuthService::loginUser(const std::string &username, const std::string &password) {
  const User *user = m_userManager.getByUsername(username);

  if (user == nullptr) {
    return false;
  }

  if (!PasswordHasher::verify(password, user->getPasswordSalt(), user->getPasswordHash())) {
    return false;
  }

  m_currentUserId = user->getId();

  return true;
}

void AuthService::logoutUser() {
  m_currentUserId.clear();
}

bool AuthService::isAuthenticated() const {
  return m_currentUserId.empty();
}

std::string AuthService::getCurrentUserId() const {
  return m_currentUserId;
}

const User *AuthService::getCurrentUser() const {
  return m_userManager.getById(m_currentUserId);
}
