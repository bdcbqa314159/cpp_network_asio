// #include <boost/bind.hpp>
#include <functional>
#include <iostream>

void cubeVolume(float);

int main() {

  //   boost::bind (&func)();
  auto bound_func = std::bind(&cubeVolume, 4.23f);
  bound_func();

  return 0;
}

void cubeVolume(float f) {
  std::cout << "volume of the cube: " << f * f * f << "\n";
}