#include "FileManager.h"
#include <iostream>
using namespace std;

// ----------------------- SAVE STUDENTS -----------------------
void FileManager::saveStudents(const Student students[], int count) {
    ofstream file("students.txt");

    if (!file.is_open()) {
        cout << "Error opening students.txt for writing!\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        file << students[i].getId() << ",";
        file << students[i].getName();

        string enrolled = students[i].enrolledToString();
        if (!enrolled.empty()) {
            file << "," << enrolled;
        }

        file << "\n";
    }

    file.close();
}



// ----------------------- LOAD STUDENTS -----------------------
void FileManager::loadStudents(Student students[], int& count) {
    ifstream file("students.txt");
    string line;

    if (!file.is_open()) {
        cout << "students.txt not found. Starting with an empty list.\n";
        count = 0;
        return;
    }

    count = 0;

    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, name, courseIdStr;

        getline(ss, idStr, ',');   // ID
        getline(ss, name, ',');    // Name

        int id = stoi(idStr);
        Student s(id, name);

        while (getline(ss, courseIdStr, ',')) {
            int cid = stoi(courseIdStr);
            s.enroll(cid);
        }

        students[count++] = s;
    }

    file.close();
}



// ----------------------- SAVE COURSES -----------------------
void FileManager::saveCourses(const Course courses[], int count) {
    ofstream file("courses.txt");

    if (!file.is_open()) {
        cout << "Error opening courses.txt for writing!\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        file << courses[i].getId() << ",";
        file << courses[i].getName() << ",";
        file << courses[i].getCapacity();

        string enrolled = courses[i].enrolledToString();
        if (!enrolled.empty()) {
            file << "," << enrolled;
        }

        file << "\n";
    }

    file.close();
}



// ----------------------- LOAD COURSES -----------------------
void FileManager::loadCourses(Course courses[], int& count) {
    ifstream file("courses.txt");
    string line;

    if (!file.is_open()) {
        cout << "courses.txt not found. Starting empty.\n";
        count = 0;
        return;
    }

    count = 0;

    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, name, capStr, studentIdStr;

        getline(ss, idStr, ',');   // course ID
        getline(ss, name, ',');    // course name
        getline(ss, capStr, ',');  // capacity

        int id = stoi(idStr);
        int capacity = stoi(capStr);

        Course c(id, name, capacity);

        while (getline(ss, studentIdStr, ',')) {
            int sid = stoi(studentIdStr);
            c.enrollStudent(sid);
        }

        courses[count++] = c;
    }

    file.close();
}
