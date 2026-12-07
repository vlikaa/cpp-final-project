#include "TransactionService.h"

#include "AuthService.h"
#include "CurrencyService.h"
#include "../utils/IdGenerator.h"
#include "../exceptions/NotAuthenticatedException.h"
#include "../utils/FileStorage.h"

TransactionService::TransactionService(TransactionManager &transactionManager, const CategoryManager &categoryManager,
                                       const CurrencyManager &currencyManager, const AuthService &authService,
                                       CurrencyService &currencyService)
  : m_transactionManager(transactionManager), m_categoryManager(categoryManager), m_currencyManager(currencyManager),
    m_authService(authService), m_currencyService(currencyService) {
}

void TransactionService::AddTransaction(const TransactionDTO &dto) const {
  auto userId = m_authService.getCurrentUserId();
  auto category = m_categoryManager.getByName(dto.categoryName);
  auto currency = m_currencyManager.getByCode(dto.currencyCode);

  if (category == nullptr) {
    throw std::invalid_argument("Category not found: " + dto.categoryName);
  }

  if (currency == nullptr) {
    throw std::invalid_argument("currency not found: " + dto.currencyCode);
  }

  m_transactionManager.add(Transaction(
    IdGenerator::generate(),
    userId,
    dto.type,
    category->getId(),
    currency->getId(),
    dto.amount
  ));

  FileStorage::save("../data/transactions.json", m_transactionManager.getAll());
}

std::vector<TransactionDTO> TransactionService::getTransactionsById(const std::string &userId) const {
  std::vector<TransactionDTO> result;

  for (const auto &t: m_transactionManager.getAllByUserId(userId)) {
    const auto category = m_categoryManager.getById(t.getCategoryId());
    const auto currency = m_currencyManager.getById(t.getCurrencyId());

    auto categoryName = category == nullptr ? "-" : category->getName();
    auto currencyName = currency == nullptr ? "-" : currency->getCode();
    auto amount = t.getAmount();

    double amountAZN;
    double amountUSD;
    double amountRUB;

    try {
      amountAZN = m_currencyService.convert(amount, currencyName, "AZN");
    } catch (std::runtime_error &) {
      amountAZN = 0;
    }
    try {
      amountUSD = m_currencyService.convert(amount, currencyName, "USD");
    } catch (std::runtime_error &) {
      amountUSD = 0;
    }
    try {
      amountRUB = m_currencyService.convert(amount, currencyName, "RUB");
    } catch (std::runtime_error &) {
      amountRUB = 0;
    }

    result.emplace_back(std::move(categoryName), std::move(currencyName), "", amount, t.getTransactionType(), amountAZN,
                        amountUSD, amountRUB);
  }

  return result;
}

std::vector<TransactionDTO> TransactionService::getSortedByCategory(const std::string &userId) const {
  auto result = getTransactionsById(userId);

  std::ranges::sort(result, [](const TransactionDTO &a, const TransactionDTO &b) {
    return a.categoryName < b.categoryName;
  });

  return result;
}

std::vector<TransactionDTO> TransactionService::getSortedByCurrency(const std::string &userId) const {
  auto result = getTransactionsById(userId);

  std::ranges::sort(result, [](const TransactionDTO &a, const TransactionDTO &b) {
    return a.currencyCode < b.currencyCode;
  });

  return result;
}

std::vector<TransactionDTO> TransactionService::getSortedByAmount(const std::string &userId) const {
  auto result = getTransactionsById(userId);

  std::ranges::sort(result, [](const TransactionDTO &a, const TransactionDTO &b) {
    return a.amount < b.amount;
  });

  return result;
}

std::vector<TransactionDTO> TransactionService::getSortedByAmountIncreasing(const std::string &userId) const {
  auto result = getTransactionsById(userId);

  std::ranges::sort(result, [](const TransactionDTO &a, const TransactionDTO &b) {
    return a.amount < b.amount;
  });

  return result;
}

std::vector<TransactionDTO> TransactionService::getSortedByAmountDecreasing(const std::string &userId) const {
  auto result = getTransactionsById(userId);

  std::ranges::sort(result, [](const TransactionDTO &a, const TransactionDTO &b) {
    return a.amount > b.amount;
  });

  return result;
}

std::vector<TransactionDTO> TransactionService::getSortedByType(const std::string &userId) const {
  auto result = getTransactionsById(userId);

  std::ranges::sort(result, [](const TransactionDTO &a, const TransactionDTO &b) {
    return a.type < b.type;
  });

  return result;
}
