#include "Application.h"
#include "../data/DefaultData.h"
#include "../utils/IdGenerator.h"
#include "../utils/FileStorage.h"
#include "../ui/ConsoleUI.h"


Application::Application()
  : m_authService(m_appData.userManager),
    m_transactionService(m_appData.transactionManager, m_appData.categoryManager, m_appData.currencyManager,
                         m_authService, m_currencyService),
    m_categoryService(m_appData.categoryManager, m_appData.transactionManager),
    m_currencyService(m_appData.currencyManager),
    m_consoleUI(m_transactionService, m_authService, m_categoryService, m_currencyService) {
}

void Application::run() {
  if (isFirstRun()) {
    initializeData();
  } else {
    if (!loadData()) {
      return;
    }
  }

  m_consoleUI.run();
}

bool Application::isFirstRun() const {
  if (!std::filesystem::exists("../data")) {
    return true;
  }

  if (!std::filesystem::exists("../data/" + m_usersFile)
      && !std::filesystem::exists("../data/" + m_transactionsFile)
      && !std::filesystem::exists("../data/" + m_categoriesFile)
      && !std::filesystem::exists("../data/" + m_currenciesFile)
      && !std::filesystem::exists("../data/" + m_metadataFile)) {
    return true;
  }

  return false;
}

void Application::initializeData() {
  std::filesystem::create_directory("../data/");

  auto categories = DefaultData::createCategories();
  auto currencies = DefaultData::createCurrencies();

  // TODO: Загрузка мок данных
  auto mockUsers = DefaultData::createMockUsers();
  m_appData.transactionManager =
      TransactionManager(DefaultData::createMockTransactions(mockUsers, categories, currencies));
  m_appData.userManager = UserManager(mockUsers);

  m_appData.categoryManager = CategoryManager(categories);
  m_appData.currencyManager = CurrencyManager(currencies);

  saveData();
}

bool Application::loadData() {
  try {
    m_appData.userManager = UserManager(FileStorage::load<std::vector<User> >(m_usersFile));
    m_appData.transactionManager = TransactionManager(FileStorage::load<std::vector<Transaction> >(m_transactionsFile));
    m_appData.categoryManager = CategoryManager(FileStorage::load<std::vector<Category> >(m_categoriesFile));
    m_appData.currencyManager = CurrencyManager(FileStorage::load<std::vector<Currency> >(m_currenciesFile));
  } catch (std::exception &) {
    if (!ConsoleUI::recoveryOrExit()) {
      return false;
    }
    initializeData();
  }

  return true;
}

void Application::saveData() const {
  FileStorage::save("../data/users.json", m_appData.userManager.getAll());
  FileStorage::save("../data/transactions.json", m_appData.transactionManager.getAll());
  FileStorage::save("../data/categories.json", m_appData.categoryManager.getAll());
  FileStorage::save("../data/currencies.json", m_appData.currencyManager.getAll());
}
