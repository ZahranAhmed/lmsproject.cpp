#include "Course.h"
#include <iostream>
using namespace std;

Course::Course() {  // initializing the default constructor
    id = 0;
    name = "";
    capacity = 30;
    enrolledCount = 0;
}

Course::Course(int id, const string& name, int capacity) { // initializing the paramitarized constructor
    this->id = id;
    this->name = name;
    this->capacity = capacity;
    enrolledCount = 0;
}

int Course::getId() const { return id; }
string Course::getName() const { return name; }
int Course::getCapacity() const { return capacity; }
int Course::getEnrolledCount() const { return enrolledCount; }

void Course::enrollStudent(int studentId) {  //function for enrolling new students in the course
    if (enrolledCount >= capacity) {  // this checks wheather limit of enrollment has reached or not
        cout << "Cannot enroll student " << studentId << ": course is full.\n";
        return;
    }

    for (int i = 0; i < enrolledCount; i++) {
        if (enrolledStudents[i] == studentId) {// checks wheather or not the student is allready enrolled in the course 
            cout << "Student " << studentId << " is already enrolled.\n";
            return;
        }
    }
    enrolledStudents[enrolledCount++] = studentId; // this adds the student's id in the next empty slot and increase the enrolledcount
    cout << "Student " << studentId << " enrolled successfully.\n";
}

void Course::unenrollStudent(int studentId) {  // function to uneroll student fronm the course
    int index = -1;
    for (int i = 0; i < enrolledCount; i++) {  //search if the student is enrrolled in the course 
        if (enrolledStudents[i] == studentId) {
            index = i;
            break;
        }
    }
    if (index != -1) {  // if student id found
        for (int i = index; i < enrolledCount - 1; i++) {  // removes the student from the course and shifts one step left to reomove duplication
            enrolledStudents[i] = enrolledStudents[i + 1];
        }
        enrolledCount--;  //removal of duplication
    }
    else {
        cout << "Student " << studentId << " is not enrolled.\n";
    }
}

string Course::enrolledToString() const {  // for returning string
    if (enrolledCount == 0) return "";
    string result = "";                  // it returns empty string
    for (int i = 0; i < enrolledCount; i++) {
        result += to_string(enrolledStudents[i]);
        if (i != enrolledCount - 1) result += ",";  // returns string seperated by comma
    }
    return result;
}

void Course::display() const {
    cout << "Course ID: " << id << " | Name: " << name
        << " | Enrolled: " << enrolledToString()
        << " (" << enrolledCount << "/" << capacity << ")\n";
}
