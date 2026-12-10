#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "LibraryItem.h"

class Magazine : public LibraryItem {
public:
    Magazine(const std::string& title,
             const std::string& author,
             const std::string& itemID);

    void displayInfo() const override;
    bool isBorrowable() const override;
};

#endif
