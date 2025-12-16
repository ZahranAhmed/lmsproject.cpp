#include "LoginManager.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

LoginManager::LoginManager() : currentUser(nullptr), nextUserId(1000) {
    loadUsers();
    createDefaultAdmin();
}

void LoginManager::loadUsers() {
    ifstream file("users.txt");
    if (!file.is_open()) {
        cout << "No user database found. Creating new one..." << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        User user;
        user.fromFileString(line);
        users.push_back(user);

        // Update nextUserId
        if (user.getUserId() >= nextUserId) {
            nextUserId = user.getUserId() + 1;
        }
    }

    file.close();
}

void LoginManager::saveUsers() {
    ofstream file("users.txt");
    if (!file.is_open()) {
        cout << "Error saving users to file!" << endl;
        return;
    }

    for (const auto& user : users) {
        file << user.toFileString() << endl;
    }

    file.close();
}

void LoginManager::createDefaultAdmin() {
    // Create default admin if no users exist
    if (users.empty()) {
        User admin(1, "admin", "admin123", "admin", "System Administrator");
        users.push_back(admin);
        saveUsers();
        cout << "Default admin created: username=admin, password=admin123" << endl;
    }
}

bool LoginManager::login(const string& username, const string& password) {
    for (auto& user : users) {
        if (user.getUsername() == username && user.verifyPassword(password)) {
            currentUser = &user;
            cout << "\nLogin successful! Welcome, " << user.getFullName() << "!" << endl;
            return true;
        }
    }

    cout << "\nLogin failed! Invalid username or password." << endl;
    return false;
}

void LoginManager::logout() {
    if (currentUser) {
        cout << "Goodbye, " << currentUser->getFullName() << "!" << endl;
        currentUser = nullptr;
    }
}

bool LoginManager::registerUser(const string& username, const string& password,
    const string& role, const string& fullName) {
    // Check if username already exists
    if (usernameExists(username)) {
        cout << "Username already exists!" << endl;
        return false;
    }

    // Validate role
    if (role != "admin" && role != "student") {
        cout << "Invalid role! Must be 'admin' or 'student'." << endl;
        return false;
    }

    // Create new user
    User newUser(nextUserId++, username, password, role, fullName);
    users.push_back(newUser);
    saveUsers();

    cout << "\nRegistration successful!" << endl;
    cout << "User ID: " << newUser.getUserId() << endl;
    cout << "Username: " << username << endl;
    cout << "Role: " << role << endl;

    return true;
}

void LoginManager::changeCurrentUserPassword(const string& newPassword) {
    if (currentUser) {
        currentUser->changePassword(newPassword);
        saveUsers();
        cout << "Password changed successfully!" << endl;
    }
}

User* LoginManager::getCurrentUser() {
    return currentUser;
}

bool LoginManager::isLoggedIn() const {
    return currentUser != nullptr;
}

string LoginManager::getCurrentRole() const {
    return currentUser ? currentUser->getRole() : "guest";
}

bool LoginManager::addUser(const User& user) {
    if (usernameExists(user.getUsername())) {
        cout << "Username already exists!" << endl;
        return false;
    }

    users.push_back(user);
    saveUsers();
    return true;
}

bool LoginManager::removeUser(int userId) {
    for (auto it = users.begin(); it != users.end(); ++it) {
        if (it->getUserId() == userId) {
            if (currentUser && currentUser->getUserId() == userId) {
                cout << "Cannot remove yourself!" << endl;
                return false;
            }

            users.erase(it);
            saveUsers();
            cout << "User removed successfully!" << endl;
            return true;
        }
    }

    cout << "User not found!" << endl;
    return false;
}

void LoginManager::displayAllUsers() const {
    cout << "\n=== ALL USERS ===" << endl;
    cout << "ID\tUsername\tRole\t\tFull Name" << endl;
    cout << "------------------------------------------------" << endl;

    for (const auto& user : users) {
        cout << user.getUserId() << "\t"
            << user.getUsername() << "\t\t"
            << user.getRole() << "\t\t"
            << user.getFullName() << endl;
    }
    cout << "================================================" << endl;
}

bool LoginManager::usernameExists(const string& username) const {
    for (const auto& user : users) {
        if (user.getUsername() == username) {
            return true;
        }
    }
    return false;
}

bool LoginManager::userIdExists(int userId) const {
    for (const auto& user : users) {
        if (user.getUserId() == userId) {
            return true;
        }
    }
    return false;
}