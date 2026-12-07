#ifndef FINANCE_TRACKER_NOTAUTHENTICATEDEXCEPTION_H
#define FINANCE_TRACKER_NOTAUTHENTICATEDEXCEPTION_H


#include <stdexcept>

class NotAuthenticatedException : public std::runtime_error {
public:
  NotAuthenticatedException()
    : std::runtime_error("User is not authenticated") {
  }
};


#endif
