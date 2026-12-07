#ifndef FINANCE_TRACKER_CATEGORYINUSEEXCEPTION_H
#define FINANCE_TRACKER_CATEGORYINUSEEXCEPTION_H

#include <stdexcept>
#include <string>

class CategoryInUseException : public std::runtime_error {
public:
  explicit CategoryInUseException(const std::string &name)
    : std::runtime_error("Category '" + name + "' is used by existing transactions") {
  }
};

#endif
