#include "CurrencyService.h"

#include <format>

CurrencyService::CurrencyService(const CurrencyManager &manager) : m_currencyManager(manager) {
  m_rates["AZN"] = 1;
  m_rates["USD"] = 1.7;
  m_rates["RUB"] = 0.019;
}

std::vector<std::string> CurrencyService::getCurrenciesName() const {
  std::vector<std::string> result;

  for (const auto &currency: m_currencyManager.getAll()) {
    result.push_back(currency.getCode());
  }

  return result;
}

double CurrencyService::convert(const double amount, const std::string &from, const std::string &to) {
  if (!m_rates.contains(from) || !m_rates.contains(to)) {
    throw std::runtime_error(std::format("Currency {} or {} is not exist", from, to));
  }

  return amount * m_rates[from] / m_rates[to];
}
