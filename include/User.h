#ifndef USER_H
#define USER_H

#include <iosfwd>
#include <string>
#include <vector>

class User {
public:
    User() = default;
    User(const std::string& id, const std::string& userName);

    const std::string& getID() const;
    const std::string& getName() const;

    void displayInfo() const;
    void borrowItem(const std::string& itemID);
    void returnItem(const std::string& itemID);
    bool hasBorrowed(const std::string& itemID) const;

    friend std::ostream& operator<<(std::ostream& output, const User& user);

private:
    std::string userID;
    std::string name;
    std::vector<std::string> borrowedItems;
};

#endif
