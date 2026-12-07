#ifndef FINANCE_TRACKER_TRANSACTIONMANAGER_H
#define FINANCE_TRACKER_TRANSACTIONMANAGER_H

#include <vector>

#include "../models/Transaction.h"

class TransactionManager {
public:
  TransactionManager() = default;

  explicit TransactionManager(std::vector<Transaction> transactions);

  void add(const Transaction &transaction);

  [[nodiscard]] const Transaction *getById(const std::string &id) const;

  [[nodiscard]] std::vector<Transaction> getAllByUserId(const std::string &userId) const;

  [[nodiscard]] const std::vector<Transaction> &getAll() const;

  void updateById(const std::string &id, const Transaction &transaction);

  void removeById(const std::string &id);

  [[nodiscard]] bool existsByCategoryId(const std::string &categoryId) const;

private:
  std::vector<Transaction> m_transactions;
};


#endif
