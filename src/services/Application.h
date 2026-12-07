#ifndef FINANCE_TRACKER_APPLICATION_H
#define FINANCE_TRACKER_APPLICATION_H


#include <string>

#include "CategoryService.h"
#include "CurrencyService.h"
#include "../services/AuthService.h"
#include "../structures/AppData.h"
#include "../ui/ConsoleUI.h"

class Application {
public:
  Application();

  void run();

private:
  [[nodiscard]] bool isFirstRun() const;

  void initializeData();

  [[nodiscard]] bool loadData();

  void saveData() const;

  AuthService m_authService;
  TransactionService m_transactionService;
  CategoryService m_categoryService;
  CurrencyService m_currencyService;

  ConsoleUI m_consoleUI;
  AppData m_appData;

  const std::string m_usersFile = "../data/users.json";
  const std::string m_transactionsFile = "../data/transactions.json";
  const std::string m_categoriesFile = "../data/categories.json";
  const std::string m_currenciesFile = "../data/currencies.json";
  const std::string m_metadataFile = "../data/metadata.json";
};


#endif
