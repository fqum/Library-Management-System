#include "Book.h"

#include <iostream>

Book::Book(const std::string& title,
           const std::string& author,
           const std::string& itemID)
    : LibraryItem(title, author, itemID), borrowed(false) {}

void Book::displayInfo() const {
    std::cout << *this << '\n';
}

bool Book::isBorrowable() const {
    return true;
}

bool Book::isBorrowed() const {
    return borrowed;
}

void Book::borrow() {
    borrowed = true;
}

void Book::returnBook() {
    borrowed = false;
}

std::ostream& operator<<(std::ostream& output, const Book& book) {
    output << "Book: " << book.title << " by " << book.author
           << " [ID: " << book.itemID << "]";

    if (book.borrowed) {
        output << " - Status: Borrowed";
    } else {
        output << " - Status: Available";
    }

    return output;
}
