#pragma once

#include <exception>
#include <string>

class ShaderException : public std::exception
{
  private:
    std::string message;

  public:
    ShaderException(std::string msg) : message(msg) {}

    const char *what() const noexcept { return message.c_str(); }
};
