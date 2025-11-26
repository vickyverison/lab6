// Viktoriia Kuzmenko, group K-25.
// Project 6, variant 8.

#include <iostream>
#include <random>
#include <vector>
#include <string>

class GuessCoroutine
{
public:
  GuessCoroutine(int low = 1, int high = 100)
      : low_(low), high_(high), finished_(false)
  {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(low_, high_);
    secret_ = dist(gen);
  }

  int operator()(int guess)
  {
    if (finished_)
    {
      return 0;
    }

    if (guess < secret_)
    {
      return -1;
    }
    else if (guess > secret_)
    {
      return 1;
    }
    else
    {
      finished_ = true;
      return 0;
    }
  }

  bool isFinished() const
  {
    return finished_;
  }

  int getSecret() const
  {
    return secret_;
  }

private:
  int low_;
  int high_;
  int secret_;
  bool finished_;
};

struct Step
{
  int moveNumber;
  int guess;
  int answer;
  std::string text;
};

int main()
{
  std::cout << "=== Program Project 6: Variant 8 - Guess the number (version 1) ===\n\n";

  GuessCoroutine game(1, 100);

  int low = 1;
  int high = 100;

  std::vector<Step> protocol;
  int move = 0;

  while (!game.isFinished() && low <= high)
  {
    ++move;
    int guess = (low + high) / 2;

    int answer = game(guess);

    std::string text;
    if (answer < 0)
    {
      text = "My guess is smaller than the secret number.";
      low = guess + 1;
    }
    else if (answer > 0)
    {
      text = "My guess is greater than the secret number.";
      high = guess - 1;
    }
    else
    {
      text = "I guessed the number!";
    }

    protocol.push_back({move, guess, answer, text});

    if (answer == 0)
    {
      break;
    }
  }

  std::cout << "Game protocol:\n";
  for (const auto &step : protocol)
  {
    std::cout << "Move " << step.moveNumber
              << ": guess = " << step.guess
              << ", answer = " << step.answer
              << " -> " << step.text << "\n";
  }

  std::cout << "\nSecret number was: " << game.getSecret() << "\n";
  std::cout << "Total moves: " << protocol.size() << "\n";

  return 0;
}
