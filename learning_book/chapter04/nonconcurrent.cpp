#include <iostream>

void print1();
void print2();

int main() {
  print1();
  print2();
  return 0;
}

void print1() {
  for (int i = 0; i < 5; ++i) {
    std::cout << "[print1] Line: " << i << "\n";
  }
}

void print2() {
  for (int i = 0; i < 5; ++i) {
    std::cout << "[print2] Line: " << i << "\n";
  }
}