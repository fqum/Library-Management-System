#ifndef BOOK_H
#define BOOK_H

#include "LibraryItem.h"

#include <iosfwd>

class Book : public LibraryItem {
public:
    Book(const std::string& title,
         const std::string& author,
         const std::string& itemID);

    void displayInfo() const override;
    bool isBorrowable() const override;
    bool isBorrowed() const;

    void borrow();
    void returnBook();

    friend std::ostream& operator<<(std::ostream& output, const Book& book);

private:
    bool borrowed;
};

#endif
