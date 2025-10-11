// #include <boost/bind.hpp>
#include <functional>
#include <iostream>

class TheClass {
public:
  void identity(std::string name, int age, float height) {
    std::cout << "Name: " << name << "\n";
    std::cout << "Age: " << age << "\n";
    std::cout << "Height: " << height << "\n";
  }
};

int main() {

  //   boost::bind (&func)();
  TheClass cls;
  auto bound_func = std::bind(&TheClass::identity, &cls, "John", 25, 68.89f);
  bound_func();

  return 0;
}
