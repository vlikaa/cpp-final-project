#ifndef FINANCE_TRACKER_CURRENCYMANAGER_H
#define FINANCE_TRACKER_CURRENCYMANAGER_H

#include <vector>

#include "../models/Currency.h"

class CurrencyManager {
public:
  CurrencyManager() = default;

  explicit CurrencyManager(std::vector<Currency> currencies);

  void add(const Currency &currency);

  [[nodiscard]] const Currency *getById(const std::string &id) const;

  [[nodiscard]] const Currency *getByCode(const std::string &code) const;

  [[nodiscard]] const std::vector<Currency> &getAll() const;

  void updateById(const std::string &id, const Currency &currency);

  bool removeById(const std::string &id);

private:
  std::vector<Currency> m_currencies;
};


#endif
