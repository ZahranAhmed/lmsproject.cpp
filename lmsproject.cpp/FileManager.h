#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include "Student.h"
#include "Course.h"

class FileManager {
public:
    static void saveStudents(const Student students[], int count);
    static void loadStudents(Student students[], int& count);

    static void saveCourses(const Course courses[], int count);
    static void loadCourses(Course courses[], int& count);
};
#pragma once
