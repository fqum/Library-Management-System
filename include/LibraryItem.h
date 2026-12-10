#ifndef LIBRARY_ITEM_H
#define LIBRARY_ITEM_H

#include <string>

class LibraryItem {
protected:
    std::string title;
    std::string author;
    std::string itemID;

public:
    LibraryItem(const std::string& itemTitle,
                const std::string& itemAuthor,
                const std::string& id)
        : title(itemTitle), author(itemAuthor), itemID(id) {}

    virtual ~LibraryItem() = default;

    const std::string& getID() const { return itemID; }
    const std::string& getTitle() const { return title; }
    const std::string& getAuthor() const { return author; }

    virtual void displayInfo() const = 0;
    virtual bool isBorrowable() const = 0;
};

#endif
