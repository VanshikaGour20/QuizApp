// QuizApp.cpp
// Simple console quiz application for Visual Studio 2022 (C++17-compatible)

#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <limits>

// A question with text, choices and index of correct answer (0-based)
struct Question {
    std::string text;
    std::vector<std::string> choices;
    int correctIndex; // 0-based
};

// Ask one question, validate input, return 1 if correct, 0 if wrong.
int askQuestion(const Question& q) {
    std::cout << q.text << "\n";
    for (size_t i = 0; i < q.choices.size(); ++i)
        std::cout << "  " << (i + 1) << ". " << q.choices[i] << "\n";

    std::string line;
    int selected = -1;
    while (true) {
        std::cout << "Your answer (1-" << q.choices.size() << "): ";
        if (!std::getline(std::cin, line)) { // EOF or stream error
            return 0;
        }
        try {
            selected = std::stoi(line);
        }
        catch (...) {
            std::cout << "Please enter a number.\n";
            continue;
        }
        if (selected >= 1 && selected <= static_cast<int>(q.choices.size())) break;
        std::cout << "Choice out of range. Try again.\n";
    }

    if ((selected - 1) == q.correctIndex) {
        std::cout << "Correct!\n";
        return 1;
    }
    else {
        std::cout << "Wrong. Correct answer: " << q.choices[q.correctIndex] << "\n";
        return 0;
    }
}

int main() {
    std::vector<Question> questions = {
        { "What is the capital of France?",
          { "Berlin", "London", "Paris", "Rome" }, 2 },
        { "Which language is this program written in?",
          { "Python", "JavaScript", "C++", "Java" }, 2 },
        { "2 + 2 = ?",
          { "3", "4", "5", "22" }, 1 },
        { "Which planet is known as the Red Planet?",
          { "Earth", "Mars", "Jupiter", "Saturn" }, 1 }
    };

    // Shuffle questions for variety:
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(questions.begin(), questions.end(), g);

    std::cout << "=== Welcome to the Quiz App ===\n\n";
    int score = 0;
    for (size_t i = 0; i < questions.size(); ++i) {
        std::cout << "Question " << (i + 1) << " of " << questions.size() << ":\n";
        score += askQuestion(questions[i]);
        std::cout << "\n";
    }

    std::cout << "Quiz finished!\n";
    std::cout << "Your score: " << score << " / " << questions.size() << "\n";
    double percentage = (100.0 * score) / questions.size();
    std::cout << "Percentage: " << percentage << "%\n";

    std::cout << "Press Enter to exit...";
    std::string tmp;
    std::getline(std::cin, tmp);

    return 0;
}
