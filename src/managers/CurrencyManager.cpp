#include "CurrencyManager.h"

CurrencyManager::CurrencyManager(std::vector<Currency> currencies) : m_currencies(std::move(currencies)) {
}

void CurrencyManager::add(const Currency &currency) {
  if (getByCode(currency.getCode()) != nullptr) {
    throw std::runtime_error("Currency already exists");
  }

  m_currencies.push_back(currency);
}

const Currency *CurrencyManager::getById(const std::string &id) const {
  for (const auto &c: m_currencies) {
    if (c.getId() == id) {
      return &c;
    }
  }
  return nullptr;
}

const Currency *CurrencyManager::getByCode(const std::string &code) const {
  for (const auto &c: m_currencies) {
    if (c.getCode() == code) {
      return &c;
    }
  }
  return nullptr;
}

const std::vector<Currency> &CurrencyManager::getAll() const {
  return m_currencies;
}

void CurrencyManager::updateById(const std::string &id, const Currency &currency) {
  for (auto &c: m_currencies) {
    if (c.getId() == id) {
      c.setCode(currency.getCode());
      break;
    }
  }
}

bool CurrencyManager::removeById(const std::string &id) {
  for (auto it = m_currencies.begin(); it != m_currencies.end(); ++it) {
    if (it->getId() == id) {
      m_currencies.erase(it);
      return true;
    }
  }
  return false;
}
