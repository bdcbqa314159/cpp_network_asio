#include "pwdFun.hpp"
#include <cstdlib>
#include <ctime>

std::string PasswordGenerator::Generate(int length) {
  int randomNumber{};
  std::string password{};
  std::srand(std::time(0));
  for (int i = 0; i < length; ++i) {
    randomNumber = std::rand() % 94 + 33;
    password += static_cast<char>(randomNumber);
  }
  return password;
}