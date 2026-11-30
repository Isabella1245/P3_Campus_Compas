//
// Created by Isabella on 11/29/2026.
//

#include "Class.h"
#include "Student.h"

Class::Class() {
    code = "XXX0000";
    locID = -1;
    num_students = 0;
}

Class::Class(std::string m_code, int m_locID) {
    code = m_code;
    locID = m_locID;
    num_students = 0;
}

void Class::setCode(std::string m_code) {
    code = m_code;
}
void Class::setLocID(int m_locID) {
    locID = m_locID;
}
std::string Class::getCode() {
    return code;
}
int Class::getLocID() {
    return locID;
}
std::vector<Student*> Class::getStudents() {
    return students;
}

//this class gets called on only from students, so dont call student.addclass here
bool Class::addStudent(Student* m_student) {
    //verify student is not already in the class
    for (auto& s : students) {
        if (s == m_student) {
            return false; //student already in class
        }
    }
    students.push_back(m_student);
    num_students++; //increment number of students in this class
    return true;
}
//this class gets called on only from student, so dont call the student.removeclass here
bool Class::removeStudent(Student* m_student) {
    //verify student is actually in the class
    for (auto it = students.begin(); it != students.end(); ++it) {
        if (*it == m_student) {
            students.erase(it);
            num_students--;
            return true;
        }
    }
    //otherwise, student is not in the class
    return false;
}