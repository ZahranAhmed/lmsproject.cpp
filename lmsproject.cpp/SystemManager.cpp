#include "SystemManager.h"
#include "FileManager.h"
#include <iostream>
using namespace std;

SystemManager::SystemManager() {
    studentCount = 0;
    courseCount = 0;
    // authManager initialization removed
}

// REMOVE all authentication methods from SystemManager.cpp
// Keep only your original methods

void SystemManager::addStudent(const Student& s) {
    if (studentCount < 100) students[studentCount++] = s;
}

void SystemManager::addCourse(const Course& c) {
    if (courseCount < 100) courses[courseCount++] = c;
}

Student* SystemManager::findStudent(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getId() == id) return &students[i];
    }
    return nullptr;
}

Course* SystemManager::findCourse(int id) {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].getId() == id) return &courses[i];
    }
    return nullptr;
}

void SystemManager::enrollStudentInCourse(int studentId, int courseId) {
    Student* s = findStudent(studentId);
    Course* c = findCourse(courseId);

    if (s && c) {
        s->enroll(courseId);
        c->enrollStudent(studentId);
    }
}

void SystemManager::showAllStudents() const {
    for (int i = 0; i < studentCount; i++) {
        students[i].display();
    }
}

void SystemManager::showAllCourses() const {
    for (int i = 0; i < courseCount; i++) {
        courses[i].display();
    }
}

void SystemManager::saveData() {
    FileManager::saveStudents(students, studentCount);
    FileManager::saveCourses(courses, courseCount);
}

void SystemManager::loadData() {
    FileManager::loadStudents(students, studentCount);
    FileManager::loadCourses(courses, courseCount);
}