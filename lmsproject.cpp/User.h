#pragma once
#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
    int userId;
    std::string username;
    std::string password;
    std::string role; // "admin" or "student"
    std::string fullName;

public:
    User();
    User(int id, const std::string& username, const std::string& password,
        const std::string& role, const std::string& fullName);

    virtual ~User() {}

    // Getters
    int getUserId() const;
    std::string getUsername() const;
    std::string getRole() const;
    std::string getFullName() const;

    // Authentication
    bool verifyPassword(const std::string& inputPassword) const;
    void changePassword(const std::string& newPassword);

    // Display
    virtual void displayInfo() const;

    // File operations
    virtual std::string toFileString() const;
    void fromFileString(const std::string& fileString);
};

#endif