#ifndef FINANCE_TRACKER_DEFAULTDATA_H
#define FINANCE_TRACKER_DEFAULTDATA_H


#include <vector>

#include "../models/User.h"
#include "../models/Category.h"
#include "../models/Currency.h"
#include "../models/Transaction.h"

class DefaultData {
public:
  static std::vector<Category> createCategories();

  static std::vector<Currency> createCurrencies();

  static std::vector<User> createMockUsers();

  static std::vector<Transaction> createMockTransactions(const std::vector<User> &users,
                                                         const std::vector<Category> &categories,
                                                         const std::vector<Currency> &currencies);
};


#endif
