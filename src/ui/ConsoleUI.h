#ifndef FINANCE_TRACKER_CONSOLEUI_H
#define FINANCE_TRACKER_CONSOLEUI_H


#include "../services/TransactionService.h"
#include "../services/CategoryService.h"
#include "../services/CurrencyService.h"
#include "../structures/AppData.h"


class ConsoleUI {
public:
  ConsoleUI(TransactionService &transactionService, AuthService &authService,
            CategoryService &categoryService, CurrencyService &currencyService);

  void run() const;

  [[nodiscard]] static bool recoveryOrExit();

private:
  TransactionService &m_transactionService;
  AuthService &m_authService;
  CategoryService &m_categoryService;
  CurrencyService &m_currencyService;
};


#endif
