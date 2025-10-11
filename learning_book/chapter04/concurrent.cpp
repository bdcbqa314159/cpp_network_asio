#include <boost/chrono.hpp>
#include <boost/thread.hpp>
#include <iostream>

void print1();
void print2();

int main() {

  boost::thread_group threads;
  threads.create_thread(print1);
  threads.create_thread(print2);
  threads.join_all();

  return 0;
}

void print1() {
  for (int i = 0; i < 5; ++i) {
    boost::this_thread::sleep_for(boost::chrono::milliseconds{500});
    std::cout << "[print1] Line: " << i << "\n";
  }
}

void print2() {
  for (int i = 0; i < 5; ++i) {
    boost::this_thread::sleep_for(boost::chrono::milliseconds{500});
    std::cout << "[print2] Line: " << i << "\n";
  }
}