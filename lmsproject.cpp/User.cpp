#include "User.h"
#include <iostream>
#include <sstream>

using namespace std;

User::User() : userId(0), username(""), password(""), role(""), fullName("") {}

User::User(int id, const string& username, const string& password,
    const string& role, const string& fullName)
    : userId(id), username(username), password(password),
    role(role), fullName(fullName) {
}

int User::getUserId() const { return userId; }
string User::getUsername() const { return username; }
string User::getRole() const { return role; }
string User::getFullName() const { return fullName; }

bool User::verifyPassword(const string& inputPassword) const {
    return password == inputPassword; // Simple comparison - in real app, hash passwords
}

void User::changePassword(const string& newPassword) {
    password = newPassword;
}

void User::displayInfo() const {
    cout << "\n=== USER INFO ===" << endl;
    cout << "User ID: " << userId << endl;
    cout << "Username: " << username << endl;
    cout << "Full Name: " << fullName << endl;
    cout << "Role: " << role << endl;
    cout << "=================" << endl;
}

string User::toFileString() const {
    stringstream ss;
    ss << userId << "," << username << "," << password << ","
        << role << "," << fullName;
    return ss.str();
}

void User::fromFileString(const string& fileString) {
    stringstream ss(fileString);
    string token;

    getline(ss, token, ',');
    userId = stoi(token);

    getline(ss, username, ',');
    getline(ss, password, ',');
    getline(ss, role, ',');
    getline(ss, fullName, ',');
}