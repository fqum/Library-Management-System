#include "LibraryException.h"
#include "LibrarySystem.h"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

std::string readLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;

        std::string value;
        if (!std::getline(std::cin, value)) {
            std::cout << "\nInput ended. Program closed.\n";
            std::exit(0);
        }

        const std::size_t first = value.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            const std::size_t last = value.find_last_not_of(" \t\r\n");
            return value.substr(first, last - first + 1);
        }

        std::cout << "This field cannot be empty.\n";
    }
}

int readChoice() {
    while (true) {
        const std::string input = readLine("Enter choice: ");

        try {
            std::size_t position = 0;
            const int choice = std::stoi(input, &position);
            if (position == input.size() && choice >= 1 && choice <= 8) {
                return choice;
            }
        } catch (const std::exception&) {
            // Display the same message for invalid text and out-of-range choices.
        }

        std::cout << "Please enter a number from 1 to 8.\n";
    }
}

void logTransaction(const std::string& message) {
    std::error_code error;
    std::filesystem::create_directories("logs", error);

    std::ofstream file("logs/transactions.txt", std::ios::app);
    if (!file) {
        std::cout << "Warning: transaction could not be written to the log file.\n";
        return;
    }

    const std::time_t now = std::chrono::system_clock::to_time_t(
        std::chrono::system_clock::now());
    const std::tm* localTime = std::localtime(&now);

    if (localTime != nullptr) {
        file << '[' << std::put_time(localTime, "%Y-%m-%d %H:%M:%S")
             << "] " << message << '\n';
    }
}

int main() {
    LibrarySystem library;

    while (true) {
        std::cout << "\n===== Library Menu =====\n";
        std::cout << "1. Add Book\n";
        std::cout << "2. Add Magazine\n";
        std::cout << "3. Register User\n";
        std::cout << "4. Borrow Book\n";
        std::cout << "5. Return Book\n";
        std::cout << "6. View All Items\n";
        std::cout << "7. View All Users\n";
        std::cout << "8. Exit\n";

        const int choice = readChoice();

        try {
            if (choice == 1) {
                const std::string id = readLine("Book ID: ");
                const std::string title = readLine("Title: ");
                const std::string author = readLine("Author: ");

                library.addBook(id, title, author);
                logTransaction("Added book " + id + " - " + title);
                std::cout << "Book added successfully.\n";
            } else if (choice == 2) {
                const std::string id = readLine("Magazine ID: ");
                const std::string title = readLine("Title: ");
                const std::string author = readLine("Author: ");

                library.addMagazine(id, title, author);
                logTransaction("Added magazine " + id + " - " + title);
                std::cout << "Magazine added successfully.\n";
            } else if (choice == 3) {
                const std::string userID = readLine("User ID: ");
                const std::string name = readLine("Name: ");

                library.registerUser(userID, name);
                logTransaction("Registered user " + userID + " - " + name);
                std::cout << "User registered successfully.\n";
            } else if (choice == 4) {
                const std::string userID = readLine("User ID: ");
                const std::string bookID = readLine("Book ID: ");

                library.borrowBook(userID, bookID);
                logTransaction("User " + userID + " borrowed book " + bookID);
                std::cout << "Book borrowed successfully.\n";
            } else if (choice == 5) {
                const std::string userID = readLine("User ID: ");
                const std::string bookID = readLine("Book ID: ");

                library.returnBook(userID, bookID);
                logTransaction("User " + userID + " returned book " + bookID);
                std::cout << "Book returned successfully.\n";
            } else if (choice == 6) {
                library.viewItems();
            } else if (choice == 7) {
                library.viewUsers();
            } else {
                std::cout << "Program ended.\n";
                return 0;
            }
        } catch (const LibraryException& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}
