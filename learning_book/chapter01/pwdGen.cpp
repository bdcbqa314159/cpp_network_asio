#include "pwdFun.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main() {

  int passLen{};
  std::cout << "Define password length: ";
  std::cin >> passLen;
  PasswordGenerator pg;
  std::string password = pg.Generate(passLen);
  std::cout << "Generated password: " << password << std::endl;

  return 0;
}