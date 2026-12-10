#include "Magazine.h"

#include <iostream>

Magazine::Magazine(const std::string& title,
                   const std::string& author,
                   const std::string& itemID)
    : LibraryItem(title, author, itemID) {}

void Magazine::displayInfo() const {
    std::cout << "Magazine: " << title << " by " << author
              << " [ID: " << itemID << "] - Not Borrowable\n";
}

bool Magazine::isBorrowable() const {
    return false;
}
