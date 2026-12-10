#include "User.h"

#include <algorithm>
#include <iostream>

User::User(const std::string& id, const std::string& userName)
    : userID(id), name(userName) {}

const std::string& User::getID() const {
    return userID;
}

const std::string& User::getName() const {
    return name;
}

void User::displayInfo() const {
    std::cout << *this << '\n';
}

void User::borrowItem(const std::string& itemID) {
    if (!hasBorrowed(itemID)) {
        borrowedItems.push_back(itemID);
    }
}

void User::returnItem(const std::string& itemID) {
    const auto item = std::find(borrowedItems.begin(), borrowedItems.end(), itemID);
    if (item != borrowedItems.end()) {
        borrowedItems.erase(item);
    }
}

bool User::hasBorrowed(const std::string& itemID) const {
    return std::find(borrowedItems.begin(), borrowedItems.end(), itemID) != borrowedItems.end();
}

std::ostream& operator<<(std::ostream& output, const User& user) {
    output << "User: " << user.name << " [ID: " << user.userID << "]\n";

    if (user.borrowedItems.empty()) {
        output << "  No borrowed items.";
    } else {
        output << "  Borrowed items: ";
        for (const std::string& item : user.borrowedItems) {
            output << item << ' ';
        }
    }

    return output;
}
