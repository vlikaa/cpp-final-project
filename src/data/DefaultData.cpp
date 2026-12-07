#include "DefaultData.h"

#include <random>

#include "../utils/IdGenerator.h"
#include "../utils/PasswordHasher.h"

std::vector<Category> DefaultData::createCategories() {
  std::vector<Category> categories;

  categories.emplace_back(IdGenerator::generate(), "Food");
  categories.emplace_back(IdGenerator::generate(), "Entertainment");
  categories.emplace_back(IdGenerator::generate(), "Cinema");

  return categories;
}

std::vector<Currency> DefaultData::createCurrencies() {
  std::vector<Currency> currencies;

  currencies.emplace_back(IdGenerator::generate(), "AZN", "₼");
  currencies.emplace_back(IdGenerator::generate(), "USD", "$");
  currencies.emplace_back(IdGenerator::generate(), "RUB", "₽");

  return currencies;
}

std::vector<User> DefaultData::createMockUsers() {
  std::vector<User> users;

  for (int i = 1; i <= 3; ++i) {
    const std::string name = "user" + std::to_string(i);
    const auto salt = PasswordHasher::generateSalt();
    const auto hash = PasswordHasher::hash(name, salt);

    users.emplace_back(IdGenerator::generate(), name, hash, salt, UserRole::User);
  }

  return users;
}

std::vector<Transaction> DefaultData::createMockTransactions(const std::vector<User> &users,
                                                             const std::vector<Category> &categories,
                                                             const std::vector<Currency> &currencies) {
  std::vector<Transaction> transactions;
  if (categories.empty() || currencies.empty()) {
    return transactions;
  }

  constexpr int transactionsPerUser = 40; // хватит, чтобы появился скролл
  std::mt19937 rng(42); // фиксированный seed
  std::uniform_int_distribution<size_t> categoryDist(0, categories.size() - 1);
  std::uniform_int_distribution<size_t> currencyDist(0, currencies.size() - 1);
  std::uniform_int_distribution<int> centsDist(100, 50000); // 1.00 .. 500.00
  std::uniform_int_distribution<int> typeDist(0, 3); // ~25% доходов

  for (const auto &user: users) {
    for (int i = 0; i < transactionsPerUser; ++i) {
      const auto type = typeDist(rng) == 0 ? TransactionType::Income : TransactionType::Expense;
      const double amount = centsDist(rng) / 100.0;

      transactions.emplace_back(
        IdGenerator::generate(),
        user.getId(),
        type,
        categories[categoryDist(rng)].getId(),
        currencies[currencyDist(rng)].getId(),
        amount
      );
    }
  }

  return transactions;
}
