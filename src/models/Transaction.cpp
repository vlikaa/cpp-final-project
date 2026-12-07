#include "Transaction.h"

#include <utility>

Transaction::Transaction(std::string id, std::string userId, const TransactionType type, std::string categoryId,
                         std::string currencyId,
                         const double amount)
  : m_id(std::move(id)), m_userId(std::move(userId)), m_type(type), m_categoryId(std::move(categoryId)),
    m_currencyId(std::move(currencyId)), m_amount(amount) {
}

void Transaction::setId(std::string id) {
  m_id = std::move(id);
}

void Transaction::setUserId(std::string userId) {
  m_userId = std::move(userId);
}

void Transaction::setTransactionType(const TransactionType type) {
  m_type = type;
}

void Transaction::setCategoryId(std::string categoryId) {
  m_categoryId = std::move(categoryId);
}

void Transaction::setCurrencyId(std::string currencyId) {
  m_currencyId = std::move(currencyId);
}

void Transaction::setAmount(const double amount) {
  m_amount = amount;
}

const std::string &Transaction::getId() const {
  return m_id;
}

const std::string &Transaction::getUserId() const {
  return m_userId;
}

TransactionType Transaction::getTransactionType() const {
  return m_type;
}

const std::string &Transaction::getCategoryId() const {
  return m_categoryId;
}

const std::string &Transaction::getCurrencyId() const {
  return m_currencyId;
}

double Transaction::getAmount() const {
  return m_amount;
}
