#include "LibrarySystem.h"

#include "Book.h"
#include "LibraryException.h"
#include "Magazine.h"

#include <iostream>
#include <utility>

LibraryItem* LibrarySystem::getItem(const std::string& id) {
    const auto item = catalog.find(id);
    if (item == catalog.end()) {
        return nullptr;
    }
    return item->second.get();
}

void LibrarySystem::addBook(const std::string& id,
                            const std::string& title,
                            const std::string& author) {
    if (id.empty() || title.empty() || author.empty()) {
        throw LibraryException("Book ID, title, and author cannot be empty.");
    }

    if (catalog.find(id) != catalog.end()) {
        throw LibraryException("An item with this ID already exists.");
    }

    catalog.emplace(id, std::make_unique<Book>(title, author, id));
}

void LibrarySystem::addMagazine(const std::string& id,
                                const std::string& title,
                                const std::string& author) {
    if (id.empty() || title.empty() || author.empty()) {
        throw LibraryException("Magazine ID, title, and author cannot be empty.");
    }

    if (catalog.find(id) != catalog.end()) {
        throw LibraryException("An item with this ID already exists.");
    }

    catalog.emplace(id, std::make_unique<Magazine>(title, author, id));
}

void LibrarySystem::registerUser(const std::string& userID, const std::string& name) {
    if (userID.empty() || name.empty()) {
        throw LibraryException("User ID and name cannot be empty.");
    }

    if (users.find(userID) != users.end()) {
        throw LibraryException("A user with this ID is already registered.");
    }

    users.emplace(userID, User(userID, name));
}

void LibrarySystem::borrowBook(const std::string& userID, const std::string& bookID) {
    const auto user = users.find(userID);
    if (user == users.end()) {
        throw LibraryException("User not found.");
    }

    const auto item = catalog.find(bookID);
    if (item == catalog.end()) {
        throw LibraryException("Item not found.");
    }

    Book* book = dynamic_cast<Book*>(item->second.get());
    if (book == nullptr || !book->isBorrowable()) {
        throw LibraryException("This item cannot be borrowed. Only books can be borrowed.");
    }

    if (book->isBorrowed()) {
        throw LibraryException("This book is already borrowed.");
    }

    book->borrow();
    user->second.borrowItem(bookID);
}

void LibrarySystem::returnBook(const std::string& userID, const std::string& bookID) {
    const auto user = users.find(userID);
    if (user == users.end()) {
        throw LibraryException("User not found.");
    }

    const auto item = catalog.find(bookID);
    if (item == catalog.end()) {
        throw LibraryException("Item not found.");
    }

    Book* book = dynamic_cast<Book*>(item->second.get());
    if (book == nullptr) {
        throw LibraryException("This item is not a book.");
    }

    if (!user->second.hasBorrowed(bookID)) {
        throw LibraryException("This user has not borrowed this book.");
    }

    if (!book->isBorrowed()) {
        throw LibraryException("This book is not currently borrowed.");
    }

    book->returnBook();
    user->second.returnItem(bookID);
}

void LibrarySystem::viewItems() const {
    if (catalog.empty()) {
        std::cout << "The library has no items yet.\n";
        return;
    }

    std::cout << "\n--- Library Items ---\n";
    for (const auto& item : catalog) {
        item.second->displayInfo();
    }
}

void LibrarySystem::viewUsers() const {
    if (users.empty()) {
        std::cout << "No users are registered yet.\n";
        return;
    }

    std::cout << "\n--- Registered Users ---\n";
    for (const auto& user : users) {
        user.second.displayInfo();
    }
}
