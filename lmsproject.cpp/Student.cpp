#include "Student.h" // for linkng to header file of student
using namespace std;

Student::Student() {
    id = 0;
    name = "";
    courseCount = 0;
}

Student::Student(int id, const string& name) {
    this->id = id;
    this->name = name;
    courseCount = 0;
}

int Student::getId() const { return id; }
string Student::getName() const { return name; }

void Student::enroll(int courseId) {
    for (int i = 0; i < courseCount; i++) { // loop for searching if the course is already enrroled
        if (enrolledCourses[i] == courseId) {
            cout << "Course " << courseId << " is already enrolled!\n";
            return; // already enrolled
        }
    }
    if (courseCount < 50) {  // coursecount is lessthan 50 than you are going to be able to enroole course
        enrolledCourses[courseCount++] = courseId;  // new courses are enrolled here 
        cout << "Course " << courseId << " enrolled successfully.\n";
    }
    else {
        // If array is full, show message
        cout << "You have already enrolled in the maximum number of courses (50).\n";
    }
}

void Student::unenroll(int courseId) {
    int index = -1;      //we start at index=-1 means nothing found yet
    for (int i = 0; i < courseCount; i++) {// we are searching the array for course
        if (enrolledCourses[i] == courseId) {
            index = i;                     // if course found saves its position in index;
            break;
        }
    }
    if (index != -1) {  //index!=-1 means course found we will delete it
        for (int i = index; i < courseCount - 1; i++) { //delete the course by shifting
            enrolledCourses[i] = enrolledCourses[i + 1];
        }
        courseCount--;  //for deleting the duplication
        cout << "Course " << courseId << " unenrolled successfully.\n";
    }
    else {
        cout << "Course " << courseId << " not found. Cannot unenroll.\n";
    }
}

string Student::enrolledToString() const {
    if (courseCount == 0) return "";
    string result = "";
    for (int i = 0; i < courseCount; i++) {
        result += to_string(enrolledCourses[i]); //to_string converts enrolled courses to string
        if (i != courseCount - 1) result += ",";  // this adds comma after every element except for the last one
    }
    return result;
}

void Student::display() const {
    cout << "Student ID: " << id << " | Name: " << name;
    if (courseCount == 0)
        cout << " | Enrolled: (none)\n";
    else
        cout << " | Enrolled: " << enrolledToString() << "\n";
}
