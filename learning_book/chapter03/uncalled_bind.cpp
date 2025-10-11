// #include <boost/bind.hpp>
#include <functional>
#include <iostream>

void func();

int main() {

  //   boost::bind (&func)();
  auto bound_func = std::bind(&func);
  bound_func();

  return 0;
}

void func() { std::cout << "binding function.\n"; }