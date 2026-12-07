#ifndef FINANCE_TRACKER_CURRENCY_H
#define FINANCE_TRACKER_CURRENCY_H


#include <nlohmann/json.hpp>
#include <string>

class Currency {
public:
  NLOHMANN_DEFINE_TYPE_INTRUSIVE(Currency, m_id, m_code, m_symbol)

  Currency() = default;

  Currency(std::string id, std::string code, std::string symbol);

  void setId(std::string id);

  void setCode(std::string code);

  void setSymbol(std::string symbol);

  [[nodiscard]] const std::string &getId() const;

  [[nodiscard]] const std::string &getCode() const;

  [[nodiscard]] const std::string &getSymbol() const;

private:
  std::string m_id;
  std::string m_code;
  std::string m_symbol;
};


#endif
