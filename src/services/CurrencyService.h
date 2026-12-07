#ifndef FINANCE_TRACKER_CURRENCYSERVICE_H
#define FINANCE_TRACKER_CURRENCYSERVICE_H


#include "../managers/CurrencyManager.h"

class CurrencyService {
public:
  CurrencyService(const CurrencyManager &manager);

  [[nodiscard]] std::vector<std::string> getCurrenciesName() const;

  [[nodiscard]] double convert(double amount, const std::string &from, const std::string &to);

private:
  const CurrencyManager &m_currencyManager;
  std::unordered_map<std::string, double> m_rates;
};


#endif
