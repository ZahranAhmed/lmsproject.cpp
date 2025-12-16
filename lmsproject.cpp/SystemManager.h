#pragma once
#include "Student.h"
#include "Course.h"
#include "FileManager.h"

// ADD THIS - Remove AuthManager if you had it before
#include "LoginManager.h"  // Add this include

class SystemManager {
private:
    Student students[100];
    Course courses[100];
    int studentCount;
    int courseCount;
    // REMOVE AuthManager if you had it
    // AuthManager authManager; // Remove this line

    // ADD LoginManager
    LoginManager loginManager;  // Add this line

public:
    SystemManager();

    // REMOVE old authentication methods
    // bool login(const std::string& username, const std::string& password);
    // void logout();
    // bool registerUser(...);
    // bool isLoggedIn() const;
    // std::string getCurrentRole() const;
    // User* getCurrentUser() const;

    // KEEP your original methods
    void addStudent(const Student& s);
    void addCourse(const Course& c);
    Student* findStudent(int id);
    Course* findCourse(int id);
    void enrollStudentInCourse(int studentId, int courseId);
    void showAllStudents() const;
    void showAllCourses() const;
    void saveData();
    void loadData();

    // ADD these getters for login manager
    LoginManager& getLoginManager() { return loginManager; }  // Add this
    const LoginManager& getLoginManager() const { return loginManager; }  // Add this
};