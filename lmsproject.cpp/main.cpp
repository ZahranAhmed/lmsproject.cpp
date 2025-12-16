#include <iostream>
#include "Student.h"
#include "Course.h"
#include "SystemManager.h"
#include "LoginManager.h"  // Add this

using namespace std;

// Function prototypes
void showLoginMenu();
void showAdminMenu();
void showStudentMenu();
void clearInputBuffer();

int main() {
    SystemManager system;
    LoginManager loginManager;  // Add this
    system.loadData();

    int choice = 0;
    bool running = true;

    while (running) {
        // CHECK LOGIN STATUS
        if (!loginManager.isLoggedIn()) {
            showLoginMenu();
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                clearInputBuffer();
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }

            switch (choice) {
            case 1: {
                // LOGIN
                string username, password;
                cout << "Enter username: ";
                cin >> username;
                cout << "Enter password: ";
                cin >> password;

                if (loginManager.login(username, password)) {
                    // Login successful
                    cout << "Loading system data...\n";
                }
                break;
            }

            case 2: {
                // REGISTER
                string username, password, role, fullName;
                cout << "Enter username: ";
                cin >> username;
                cout << "Enter password: ";
                cin >> password;
                cout << "Enter role (admin/student): ";
                cin >> role;
                cin.ignore(); // Clear newline
                cout << "Enter full name: ";
                getline(cin, fullName);

                loginManager.registerUser(username, password, role, fullName);
                break;
            }

            case 3:
                // EXIT
                system.saveData();
                cout << "Data saved. Exiting program...\n";
                running = false;
                break;

            default:
                cout << "Invalid choice.\n";
            }
        }
        else {
            // USER IS LOGGED IN - SHOW ROLE-BASED MENU
            string role = loginManager.getCurrentRole();

            if (role == "admin") {
                showAdminMenu();
                cout << "Enter your choice: ";

                if (!(cin >> choice)) {
                    clearInputBuffer();
                    cout << "Invalid input. Please enter a number.\n";
                    continue;
                }

                // Handle admin choices
                if (choice == 1) {
                    // Add Student
                    int id;
                    string name;

                    cout << "Enter Student ID: ";
                    if (!(cin >> id)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid ID.\n";
                        continue;
                    }

                    if (system.findStudent(id) != nullptr) {
                        cout << "Student with this ID already exists.\n";
                        continue;
                    }

                    cin.ignore();
                    cout << "Enter Student Name: ";
                    getline(cin, name);

                    if (name.empty()) {
                        cout << "Name cannot be empty.\n";
                        continue;
                    }

                    Student s(id, name);
                    system.addStudent(s);
                    cout << "Student added successfully.\n";

                }
                else if (choice == 2) {
                    // Add Course
                    int id, capacity;
                    string name;

                    cout << "Enter Course ID: ";
                    if (!(cin >> id)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid Course ID.\n";
                        continue;
                    }

                    if (system.findCourse(id) != nullptr) {
                        cout << "Course with this ID already exists.\n";
                        continue;
                    }

                    cin.ignore();
                    cout << "Enter Course Name: ";
                    getline(cin, name);

                    if (name.empty()) {
                        cout << "Course name cannot be empty.\n";
                        continue;
                    }

                    cout << "Enter Course Capacity: ";
                    if (!(cin >> capacity) || capacity <= 0) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid capacity.\n";
                        continue;
                    }

                    Course c(id, name, capacity);
                    system.addCourse(c);
                    cout << "Course added successfully.\n";

                }
                else if (choice == 3) {
                    // Enroll Student
                    int studentId, courseId;

                    cout << "Enter Student ID: ";
                    cin >> studentId;
                    cout << "Enter Course ID: ";
                    cin >> courseId;

                    system.enrollStudentInCourse(studentId, courseId);

                }
                else if (choice == 4) {
                    // Show Students
                    system.showAllStudents();

                }
                else if (choice == 5) {
                    // Show Courses
                    system.showAllCourses();

                }
                else if (choice == 6) {
                    // View All Users (Admin only)
                    loginManager.displayAllUsers();

                }
                else if (choice == 7) {
                    // Logout
                    loginManager.logout();
                    cout << "Logged out successfully.\n";

                }
                else if (choice == 8) {
                    // Exit
                    system.saveData();
                    loginManager.logout();
                    cout << "Data saved. Exiting program...\n";
                    running = false;
                }

            }
            else if (role == "student") {
                showStudentMenu();
                cout << "Enter your choice: ";

                if (!(cin >> choice)) {
                    clearInputBuffer();
                    cout << "Invalid input. Please enter a number.\n";
                    continue;
                }

                // Get current student's ID (assuming user ID matches student ID)
                int studentId = loginManager.getCurrentUser()->getUserId();

                // Handle student choices
                if (choice == 1) {
                    // View All Courses
                    system.showAllCourses();

                }
                else if (choice == 2) {
                    // Enroll in Course
                    int courseId;
                    cout << "Enter Course ID to enroll: ";
                    cin >> courseId;

                    system.enrollStudentInCourse(studentId, courseId);

                }
                else if (choice == 3) {
                    // View My Courses
                    Student* s = system.findStudent(studentId);
                    if (s) {
                        s->display();
                    }
                    else {
                        cout << "Student profile not found!\n";
                    }

                }
                else if (choice == 4) {
                    // Drop Course
                    int courseId;
                    cout << "Enter Course ID to drop: ";
                    cin >> courseId;

                    Student* s = system.findStudent(studentId);
                    Course* c = system.findCourse(courseId);

                    if (s && c) {
                        s->unenroll(courseId);
                        c->unenrollStudent(studentId);
                        cout << "Course dropped successfully.\n";
                    }

                }
                else if (choice == 5) {
                    // View Profile
                    loginManager.getCurrentUser()->displayInfo();

                }
                else if (choice == 6) {
                    // Logout
                    loginManager.logout();
                    cout << "Logged out successfully.\n";

                }
                else if (choice == 7) {
                    // Exit
                    system.saveData();
                    loginManager.logout();
                    cout << "Data saved. Exiting program...\n";
                    running = false;
                }
            }
        }
    }

    return 0;
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showLoginMenu() {
    cout << "\n===== LMS LOGIN SYSTEM =====\n";
    cout << "1. Login\n";
    cout << "2. Register\n";
    cout << "3. Exit\n";
    cout << "============================\n";
}

void showAdminMenu() {
    cout << "\n===== ADMIN MENU =====\n";
    cout << "1. Add Student\n";
    cout << "2. Add Course\n";
    cout << "3. Enroll Student in Course\n";
    cout << "4. Show All Students\n";
    cout << "5. Show All Courses\n";
    cout << "6. View All Users\n";
    cout << "7. Logout\n";
    cout << "8. Exit\n";
    cout << "======================\n";
}

void showStudentMenu() {
    cout << "\n===== STUDENT MENU =====\n";
    cout << "1. View All Courses\n";
    cout << "2. Enroll in Course\n";
    cout << "3. View My Courses\n";
    cout << "4. Drop Course\n";
    cout << "5. View My Profile\n";
    cout << "6. Logout\n";
    cout << "7. Exit\n";
    cout << "=======================\n";
}