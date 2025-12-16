#pragma once
#include <string>

class Course {
private:
    int enrolledStudents[100]; // fixed number of student's id can be stored in it
    int enrolledCount;  // this keeps track of how many students are enrroled in the course

public:
    int id;
    std::string name;
    int capacity;

    Course();
    Course(int id, const std::string& name, int capacity = 30);

    int getId() const;
    std::string getName() const;
    int getCapacity() const;
    int getEnrolledCount() const;

    void enrollStudent(int studentId);
    void unenrollStudent(int studentId);

    std::string enrolledToString() const;  // Helper function same as used earlier for returning string
    void display() const;
};
#pragma once
#pragma once
