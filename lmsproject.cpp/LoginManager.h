#pragma once
#ifndef LOGINMANAGER_H
#define LOGINMANAGER_H

#include "User.h"
#include <vector>
#include <string>

class LoginManager {
private:
    std::vector<User> users;
    User* currentUser;
    int nextUserId;

    // File operations
    void loadUsers();
    void saveUsers();

public:
    LoginManager();

    // Authentication
    bool login(const std::string& username, const std::string& password);
    void logout();
    bool registerUser(const std::string& username, const std::string& password,
        const std::string& role, const std::string& fullName);
    void changeCurrentUserPassword(const std::string& newPassword);

    // User management
    User* getCurrentUser();
    bool isLoggedIn() const;
    std::string getCurrentRole() const;

    // Admin functions
    bool addUser(const User& user);
    bool removeUser(int userId);
    void displayAllUsers() const;

    // Check existence
    bool usernameExists(const std::string& username) const;
    bool userIdExists(int userId) const;

private:
    void createDefaultAdmin();
};

#endif