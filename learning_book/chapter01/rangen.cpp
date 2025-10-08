#include <cstdlib>
#include <ctime>
#include <iostream>

int main() {

  int guessNumber{};
  std::cout << "Select number among 0 to 10: ";
  std::cin >> guessNumber;

  if (guessNumber < 0 || guessNumber > 10) {
    return 1;
  }

  std::srand(std::time(0));
  int randomNumber{std::rand() % 11};

  if (guessNumber == randomNumber) {
    std::cout << "Congratulations, " << guessNumber
              << " is your lucky number.\n";
  } else {
    std::cout << "Sorry, " << guessNumber
              << " is not your lucky number. The lucky number was "
              << randomNumber << ".\n";
  }

  return 0;
}