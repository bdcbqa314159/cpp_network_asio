#pragma once
#ifndef PWDGEN_HPP
#define PWDGEN_HPP
#include <string>

class PasswordGenerator {
public:
  std::string Generate(int length);
};

#endif // PWDGEN_HPP