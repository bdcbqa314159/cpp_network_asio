#include <functional>
#include <iostream>
#include <string>

int main() {
  std::string plainText = "";
  std::cout << "Input string and hit Enter if ready: ";
  std::cin >> plainText;
  std::hash<std::string> hashFunc;
  size_t hashText = hashFunc(plainText);
  std::cout << "Hashed value: " << hashText << std::endl;
}