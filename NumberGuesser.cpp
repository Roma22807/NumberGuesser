#include <iostream>
#include <random>
#include <string>
#include <limits>
#include <cctype>

std::string toLower(const std::string& diff) {
    std::string result = diff;
    for (char& c : result) {
        c = std::tolower(static_cast<unsigned char>(c));
    }
    return result;
}

void play(int secret, int d) {
    int count = 0;
    const bool IsDiff = (d == -1);

    while (true) {
        std::cout << "Enter your guess:\n";
        int num;

        if (!(std::cin >> num)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please enter a NUMBER between 1 and 100!\n";
            continue;
        }

        if (num < 1 || num > 100) {
            std::cout << "Number must be between 1 and 100!\n";
            continue;
        }

        if (num < secret) {
            std::cout << "My number is greater\n";
        }
        else if (num > secret) {
            std::cout << "My number is smaller\n";
        }
        else {
            std::cout << "Congratulations! You guessed it!\n";
            return;
        }

        if (!IsDiff) {
            count++;
            std::cout << "Attempts left: " << d - count << "\n";

            if (count >= d) {
                std::cout << "Game over! My number was " << secret << "\n";
                return;
            }
        }
    }
}

int main() {
    std::cout << "Welcome to the Number Guessing Game!\n";
    const int min = 1;
    const int max = 100;
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<int> dist(min, max);

    while (true) {
        int secret = dist(generator);
        std::cout << "\nI'm thinking of a number between 1 and 100. Can you guess it?\n";
        std::cout << "Select difficulty level: easy, medium, hard\n";

        std::string diff;
        std::getline(std::cin, diff);
        diff = toLower(diff);

        if (diff == "easy") {
            std::cout << "You have unlimited attempts\n";
            play(secret, -1);
        }
        else if (diff == "medium") {
            std::cout << "You have 10 tries\n";
            play(secret, 10);
        }
        else if (diff == "hard") {
            std::cout << "You have only 5 tries\n";
            play(secret, 5);
        }
        else {
            std::cout << "Invalid difficulty selected!\n";
            continue;
        }

        std::cout << "\nPlay again? (y/n): ";
        char choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (std::tolower(choice) != 'y') {
            std::cout << "Thanks for playing! Goodbye!\n";
            break;
        }
    }
    return 0;
}