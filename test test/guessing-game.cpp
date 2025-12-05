#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <string>

class GuessingGame {
private:
    int secretNumber;
    int attempts;
    int maxAttempts;
    int score;

public:
    GuessingGame() : attempts(0), score(0) {
        srand(static_cast<unsigned>(time(0)));
    }

    void displayWelcome() {
        std::cout << "\n========================================\n";
        std::cout << "      Welcome to the Guessing Game!\n";
        std::cout << "========================================\n";
        std::cout << "I'm thinking of a number between 1-20.\n";
        std::cout << "Try to guess it! You have 7 attempts.\n";
        std::cout << "Each correct guess earns you 10 points!\n\n";
    }

    void startNewGame() {
        secretNumber = (rand() % 20) + 1;
        attempts = 0;
        maxAttempts = 7;
        std::cout << "New game started! Guess the number (1-20).\n";
    }

    int getUserGuess() {
        int guess;
        for (;;) {
            std::cout << "\nAttempt " << (attempts + 1) << "/" << maxAttempts << ": ";
            if (std::cin >> guess && guess >= 1 && guess <= 20) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return guess;
            }
            std::cout << "Invalid input! Please enter a number between 1 and 20.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    bool processGuess(int guess) {
        attempts++;

        if (guess == secretNumber) {
            std::cout << "\n🎉 Correct! You found it in " << attempts << " attempt";
            if (attempts != 1) std::cout << "s";
            std::cout << "!\n";
            int points = (maxAttempts - attempts + 1) * 10;
            score += points;
            std::cout << "You earned " << points << " points!\n";
            return true;
        } else if (guess < secretNumber) {
            std::cout << "Too low! Try a higher number.\n";
        } else {
            std::cout << "Too high! Try a lower number.\n";
        }

        return false;
    }

    bool playRound() {
        startNewGame();
        while (attempts < maxAttempts) {
            int guess = getUserGuess();
            if (processGuess(guess)) {
                return true;
            }
        }

        std::cout << "\n❌ Game Over! You've used all " << maxAttempts << " attempts.\n";
        std::cout << "The number was: " << secretNumber << "\n";
        return false;
    }

    void playMultipleRounds() {
        displayWelcome();
        bool playAgain = true;

        while (playAgain) {
            playRound();

            std::cout << "\n--- Current Score: " << score << " points ---\n";
            std::cout << "\nPlay another round? (y/n): ";
            char response;
            if (std::cin >> response) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                playAgain = (response == 'y' || response == 'Y');
            }
        }

        displayFinalResults();
    }

    void displayFinalResults() {
        std::cout << "\n========================================\n";
        std::cout << "        Thanks for Playing!\n";
        std::cout << "========================================\n";
        std::cout << "Final Score: " << score << " points\n";

        if (score >= 100) {
            std::cout << "Rating: Expert Guesser! Fantastic!\n";
        } else if (score >= 50) {
            std::cout << "Rating: Great! Very Good!\n";
        } else if (score >= 20) {
            std::cout << "Rating: Good! Nice Job!\n";
        } else if (score > 0) {
            std::cout << "Rating: Not bad! Keep trying!\n";
        } else {
            std::cout << "Rating: Better luck next time!\n";
        }
        std::cout << "========================================\n";
    }
};

int main() {
    GuessingGame game;
    game.playMultipleRounds();
    return 0;
}
