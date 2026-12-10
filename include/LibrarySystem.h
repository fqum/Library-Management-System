#ifndef LIBRARY_SYSTEM_H
#define LIBRARY_SYSTEM_H

#include "LibraryItem.h"
#include "User.h"

#include <map>
#include <memory>
#include <string>

class LibrarySystem {
public:
    void addBook(const std::string& id,
                 const std::string& title,
                 const std::string& author);

    void addMagazine(const std::string& id,
                     const std::string& title,
                     const std::string& author);

    void registerUser(const std::string& userID, const std::string& name);
    void borrowBook(const std::string& userID, const std::string& bookID);
    void returnBook(const std::string& userID, const std::string& bookID);

    void viewItems() const;
    void viewUsers() const;

    LibraryItem* getItem(const std::string& id);

private:
    std::map<std::string, std::unique_ptr<LibraryItem>> catalog;
    std::map<std::string, User> users;
};

#endif
