#include <boost/random/random_device.hpp>
#include <boost/random/uniform_int_distribution.hpp>
#include <iostream>

int main() {
  int guessNumber{};
  std::cout << "Select number among 0 to 10: ";
  std::cin >> guessNumber;

  if (guessNumber < 0 || guessNumber > 10)
    return 1;
  boost::random::random_device rng;
  boost::random::uniform_int_distribution<> ten(0, 10);
  int randomNumber = ten(rng);

  if (guessNumber == randomNumber)
    std::cout << "Congratulations, " << guessNumber
              << " is your lucky number.\n";
  else
    std::cout << "Sorry, I'am thinking about number " << randomNumber << "\n";
  return 0;
}