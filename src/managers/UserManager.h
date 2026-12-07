#ifndef FINANCE_TRACKER_USERMANAGER_H
#define FINANCE_TRACKER_USERMANAGER_H

#include <vector>

#include "../models/User.h"

class UserManager {
public:
  UserManager() = default;

  explicit UserManager(std::vector<User> users);

  void add(const User &user);

  [[nodiscard]] const User *getById(const std::string &id) const;

  [[nodiscard]] const User *getByUsername(const std::string &username) const;

  [[nodiscard]] const std::vector<User> &getAll() const;

  bool updateById(const std::string &id, const User &user);

  bool removeById(const std::string &id);

private:
  std::vector<User> m_users;
};


#endif
