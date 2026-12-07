#ifndef FINANCE_TRACKER_TRANSACTIONDTO_H
#define FINANCE_TRACKER_TRANSACTIONDTO_H


#include <string>
#include <utility>
#include "../enums/TransactionType.h"

struct TransactionDTO {
  TransactionDTO() = default;

  TransactionDTO(std::string a_categoryName, std::string a_currencyCode, const double amount,
                 const TransactionType type)
    : categoryName(std::move(a_categoryName)), currencyCode(std::move(a_currencyCode)), amount(amount), type(type) {
  }

  TransactionDTO(const std::string &a_categoryName, const std::string &a_currencyCode,
                 const std::string &a_currencySymbol, const double amount,
                 const TransactionType type, const double a_amountAZN,
                 const double a_amountUSD, const double a_amountRUB)
    : TransactionDTO(a_categoryName, a_currencyCode, amount, type) {
    currencySymbol = a_currencySymbol;
    amountAZN = a_amountAZN;
    amountUSD = a_amountUSD;
    amountRUB = a_amountRUB;
  }

  std::string categoryName;
  std::string currencyCode;
  std::string currencySymbol;
  double amount{};
  TransactionType type;

  double amountAZN{};
  double amountUSD{};
  double amountRUB{};
};


#endif
