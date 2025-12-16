#pragma once// it makes sure that the programe runs only once and i used them instead of guards(ifndef,define,endif) because they are easy to use and perform the same task as the guards do
#include <string>
#include <iostream>

class Student {
private:
    int id;
    std::string name;
    int enrolledCourses[50];   // fixed-size array for fixed number of courses
    int courseCount;

public:
    Student();
    Student(int id, const std::string& name);  // & this used for referrence because if use simple name it takes more time and wastes memory

    int getId() const;
    std::string getName() const;  // using const because we don't want the constructor to change the string 

    void enroll(int courseId);
    void unenroll(int courseId);

    std::string enrolledToString() const; //for converting the enrolled coursesto the string
    void display() const;
};
#pragma once
#pragma once
