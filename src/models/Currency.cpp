#include "Currency.h"

#include <utility>

Currency::Currency(std::string id, std::string code, std::string symbol)
  : m_id(std::move(id)), m_code(std::move(code)), m_symbol(std::move(symbol)) {
}

void Currency::setId(std::string id) {
  m_id = std::move(id);
}

void Currency::setCode(std::string code) {
  m_code = std::move(code);
}

void Currency::setSymbol(std::string symbol) {
  m_symbol = std::move(symbol);
}

const std::string &Currency::getSymbol() const {
  return m_symbol;
}

const std::string &Currency::getId() const {
  return m_id;
}

const std::string &Currency::getCode() const {
  return m_code;
}
