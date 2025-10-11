// #include <boost/bind.hpp>
#include <functional>
#include <iostream>

void identity(std::string, int, float);

int main() {

  //   boost::bind (&func)();
  auto bound_func = std::bind(&identity, "John", 23, 1.43);
  bound_func();

  return 0;
}

void identity(std::string name, int age, float height) {
  std::cout << "Name: " << name << "\n";
  std::cout << "Age: " << age << "\n";
  std::cout << "Height: " << height << "\n";
}