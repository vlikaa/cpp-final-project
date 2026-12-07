#ifndef FINANCE_TRACKER_TRANSACTION_H
#define FINANCE_TRACKER_TRANSACTION_H

#include <cstddef>
#include <nlohmann/json.hpp>

#include "../enums/TransactionType.h"

class Transaction {
public:
  NLOHMANN_DEFINE_TYPE_INTRUSIVE(Transaction, m_id, m_userId, m_type, m_categoryId, m_currencyId, m_amount);

  Transaction() = default;

  Transaction(std::string id, std::string userId, TransactionType type, std::string categoryId, std::string currencyId,
              double amount);

  void setId(std::string id);

  void setUserId(std::string userId);

  void setTransactionType(TransactionType type);

  void setCategoryId(std::string categoryId);

  void setCurrencyId(std::string currencyId);

  void setAmount(double amount);

  [[nodiscard]] const std::string &getId() const;

  [[nodiscard]] const std::string &getUserId() const;

  [[nodiscard]] TransactionType getTransactionType() const;

  [[nodiscard]] const std::string &getCategoryId() const;

  [[nodiscard]] const std::string &getCurrencyId() const;

  [[nodiscard]] double getAmount() const;

private:
  std::string m_id;
  std::string m_userId;
  TransactionType m_type;
  std::string m_categoryId;
  std::string m_currencyId;
  double m_amount{};
};


#endif
