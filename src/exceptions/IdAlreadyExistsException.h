#ifndef FINANCE_TRACKER_IDALREADYEXISTSEXCEPTION_H
#define FINANCE_TRACKER_IDALREADYEXISTSEXCEPTION_H


#include <stdexcept>

class IdAlreadyExistsException : public std::runtime_error {
public:
  IdAlreadyExistsException() : std::runtime_error("Id already exists") {
  }
};


#endif
