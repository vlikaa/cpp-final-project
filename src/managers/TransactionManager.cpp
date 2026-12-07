#include "TransactionManager.h"

#include <utility>

TransactionManager::TransactionManager(std::vector<Transaction> transactions) : m_transactions(
  std::move(transactions)) {
}

void TransactionManager::add(const Transaction &transaction) {
  m_transactions.push_back(transaction);
}

const Transaction *TransactionManager::getById(const std::string &id) const {
  for (const auto &t: m_transactions) {
    if (t.getId() == id) {
      return &t;
    }
  }
  return nullptr;
}

std::vector<Transaction> TransactionManager::getAllByUserId(const std::string &userId) const {
  std::vector<Transaction> result;

  for (const auto &t: m_transactions) {
    if (t.getUserId() == userId) {
      result.push_back(t);
    }
  }

  return result;
}

const std::vector<Transaction> &TransactionManager::getAll() const {
  return m_transactions;
}

void TransactionManager::updateById(const std::string &id, const Transaction &transaction) {
  for (auto &t: m_transactions) {
    if (t.getId() == id) {
      t.setUserId(transaction.getUserId());
      t.setTransactionType(transaction.getTransactionType());
      t.setCategoryId(transaction.getCategoryId());
      t.setCurrencyId(transaction.getCurrencyId());
      t.setAmount(transaction.getAmount());
      break;
    }
  }
}

void TransactionManager::removeById(const std::string &id) {
  for (auto it = m_transactions.begin(); it != m_transactions.end(); ++it) {
    if (it->getId() == id) {
      m_transactions.erase(it);
      break;
    }
  }
}

bool TransactionManager::existsByCategoryId(const std::string &categoryId) const {
  return std::ranges::any_of(m_transactions, [&](const Transaction &t) {
    return t.getCategoryId() == categoryId;
  });
}
