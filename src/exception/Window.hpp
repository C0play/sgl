#pragma once

#include <exception>
#include <string>

class WindowException : public std::exception
{
  private:
    std::string message;

  public:
    WindowException(std::string msg) : message(msg) {}

    const char *what() const noexcept { return message.c_str(); }
};
