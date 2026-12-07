#ifndef FINANCE_TRACKER_METADATA_H
#define FINANCE_TRACKER_METADATA_H


#include "../managers/UserManager.h"
#include "../managers/CategoryManager.h"
#include "../managers/TransactionManager.h"
#include "../managers/CurrencyManager.h"
#include "../services/AuthService.h"

struct AppData {
  UserManager userManager;
  TransactionManager transactionManager;
  CategoryManager categoryManager;
  CurrencyManager currencyManager;
};

#endif
