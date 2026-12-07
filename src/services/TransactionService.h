#ifndef FINANCE_TRACKER_TRANSACTIONSERVICE_H
#define FINANCE_TRACKER_TRANSACTIONSERVICE_H


#include <vector>

#include "AuthService.h"
#include "CurrencyService.h"
#include "../dto/TransactionDTO.h"
#include "../managers/TransactionManager.h"
#include "../managers/CategoryManager.h"
#include "../managers/CurrencyManager.h"

class TransactionService {
public:
  TransactionService(TransactionManager &transactionManager, const CategoryManager &categoryManager,
                     const CurrencyManager &currencyManager, const AuthService &authService,
                     CurrencyService &currencyService);

  void AddTransaction(const TransactionDTO &transaction) const;

  [[nodiscard]] std::vector<TransactionDTO> getTransactionsById(const std::string &userId) const;

  [[nodiscard]] std::vector<TransactionDTO> getSortedByCategory(const std::string &userId) const;

  [[nodiscard]] std::vector<TransactionDTO> getSortedByCurrency(const std::string &userId) const;

  [[nodiscard]] std::vector<TransactionDTO> getSortedByAmount(const std::string &userId) const;

  [[nodiscard]] std::vector<TransactionDTO> getSortedByAmountIncreasing(const std::string &userId) const;

  [[nodiscard]] std::vector<TransactionDTO> getSortedByAmountDecreasing(const std::string &userId) const;

  [[nodiscard]] std::vector<TransactionDTO> getSortedByType(const std::string &userId) const;

private:
  TransactionManager &m_transactionManager;
  const CategoryManager &m_categoryManager;
  const CurrencyManager &m_currencyManager;
  const AuthService &m_authService;
  CurrencyService &m_currencyService;
};


#endif
