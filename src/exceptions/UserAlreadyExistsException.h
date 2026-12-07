#ifndef FINANCE_TRACKER_USERALREADYEXISTSEXCEPTION_H
#define FINANCE_TRACKER_USERALREADYEXISTSEXCEPTION_H


#include <stdexcept>

class UserAlreadyExistsException : public std::runtime_error {
public:
  UserAlreadyExistsException() : std::runtime_error("User already exists") {
  }
};


#endif
