#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>

struct Question {
    std::string question;
    std::vector<std::string> options;
    int correctAnswer; // 0-indexed
};

class IQQuiz {
private:
    std::vector<Question> questions;
    int score = 0;
    int totalQuestions = 0;

public:
    IQQuiz() {
        srand(static_cast<unsigned>(time(0)));
        initializeQuestions();
    }

    void initializeQuestions() {
        questions = {
            {
                "What is 2 + 2 * 3?",
                {"6", "8", "12", "10"},
                1
            },
            {
                "Which number is prime?",
                {"1", "4", "7", "9"},
                2
            },
            {
                "What is the next number in sequence: 2, 4, 8, 16, ?",
                {"24", "32", "28", "20"},
                1
            },
            {
                "How many sides does a hexagon have?",
                {"5", "6", "7", "8"},
                1
            },
            {
                "What is the square root of 144?",
                {"10", "11", "12", "13"},
                2
            },
            {
                "Which is the largest?",
                {"1/2", "2/3", "3/4", "4/5"},
                3
            },
            {
                "What is 15% of 200?",
                {"20", "30", "40", "50"},
                2
            },
            {
                "If a = 3 and b = 4, what is a^2 + b^2?",
                {"24", "25", "26", "27"},
                1
            },
            {
                "How many degrees in a triangle?",
                {"90", "180", "270", "360"},
                1
            },
            {
                "What is the next prime number after 11?",
                {"12", "13", "15", "17"},
                1
            }
        };
        totalQuestions = questions.size();
    }

    void displayWelcome() {
        std::cout << "\n========================================\n";
        std::cout << "       Welcome to IQ Mini Quiz!\n";
        std::cout << "========================================\n";
        std::cout << "Total Questions: " << totalQuestions << "\n";
        std::cout << "Good luck!\n\n";
    }

    void displayQuestion(int index) {
        const Question& q = questions[index];
        std::cout << "\nQuestion " << (index + 1) << " of " << totalQuestions << ":\n";
        std::cout << q.question << "\n\n";
        for (size_t i = 0; i < q.options.size(); ++i) {
            std::cout << "  " << (i + 1) << ") " << q.options[i] << "\n";
        }
    }

    int getUserAnswer() {
        int answer;
        for (;;) {
            std::cout << "\nYour answer (1-4): ";
            if (std::cin >> answer && answer >= 1 && answer <= 4) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return answer - 1; // Convert to 0-indexed
            }
            std::cout << "Invalid input! Please enter 1-4.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    void checkAnswer(int questionIndex, int userAnswer) {
        const Question& q = questions[questionIndex];
        if (userAnswer == q.correctAnswer) {
            std::cout << "\n✓ Correct!\n";
            score++;
        } else {
            std::cout << "\n✗ Wrong! The correct answer was: " << q.options[q.correctAnswer] << "\n";
        }
    }

    void displayResults() {
        std::cout << "\n========================================\n";
        std::cout << "           Quiz Complete!\n";
        std::cout << "========================================\n";
        std::cout << "Your Score: " << score << " out of " << totalQuestions << "\n";
        double percentage = (static_cast<double>(score) / totalQuestions) * 100;
        std::cout << "Percentage: " << percentage << "%\n\n";

        if (percentage >= 90) {
            std::cout << "Rating: Genius! Outstanding performance!\n";
        } else if (percentage >= 80) {
            std::cout << "Rating: Excellent! Very good job!\n";
        } else if (percentage >= 70) {
            std::cout << "Rating: Good! Nice effort!\n";
        } else if (percentage >= 60) {
            std::cout << "Rating: Fair. Keep practicing!\n";
        } else {
            std::cout << "Rating: Needs improvement. Try again!\n";
        }
        std::cout << "========================================\n";
    }

    void run() {
        displayWelcome();
        for (int i = 0; i < totalQuestions; ++i) {
            displayQuestion(i);
            int userAnswer = getUserAnswer();
            checkAnswer(i, userAnswer);
        }
        displayResults();
    }
};

int main() {
    IQQuiz quiz;
    quiz.run();
    return 0;
}
