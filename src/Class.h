//
// Created by Isabella on 11/29/2026.
//

#pragma once
#include <string>
#include <vector>
// #include "Student.h"
//bidirectional relationship with Student.h
class Student;

class Class {
private:
    std::string code;
    int locID;
    int num_students;
    std::vector <Student*> students;
public:
    Class();
    Class(std::string m_code, int m_locID);

    //getters/setters
    void setCode(std::string m_code);
    void setLocID(int m_locID);
    std::string getCode();
    int getLocID();
    bool addStudent(Student* m_student);
    bool removeStudent(Student* m_student);
    std::vector<Student*> getStudents();

    //helpers
    bool operator==(const Class& other) {
        return this->code == other.code && this->locID == other.locID;
    }
    bool operator<(const Class& other) {
        return this->code < other.code;
    }
};


