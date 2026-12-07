#ifndef FINANCE_TRACKER_AUTHSERVICE_H
#define FINANCE_TRACKER_AUTHSERVICE_H


#include "../managers/UserManager.h"

class AuthService {
public:
  explicit AuthService(UserManager &userManager);

  void registerUser(const std::string &username, const std::string &password) const;

  bool loginUser(const std::string &username, const std::string &password);

  void logoutUser();

  [[nodiscard]] bool isAuthenticated() const;

  [[nodiscard]] std::string getCurrentUserId() const;

  [[nodiscard]] const User *getCurrentUser() const;

private:
  UserManager &m_userManager;
  std::string m_currentUserId;
};


#endif
