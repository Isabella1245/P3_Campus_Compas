//
// Created by Isabella on 11/29/2026.
//

#include "Student.h"
#include "Class.h"

Student::Student() {
    name = "";
    ID = -1;
    residenceHallID = -1;
}

Student::Student(std::string m_name, int m_ID, int m_RHID) {
    name = m_name;
    ID = m_ID;
    residenceHallID = m_RHID;
}

bool Student::addClass(Class* m_class) {
    //verify student not already in class
    for (auto& c : classes) {
        if (c == m_class) {
            return false; //already in this class
        }
    }

    m_class->addStudent(this);
    classes.push_back(m_class);
    return true;
}

bool Student::removeClass(Class* m_Class) {
    //verify student is in the class
    for (auto it = classes.begin(); it != classes.end(); ++it) {
        if (*it == m_Class) {
            m_Class->removeStudent(this);
            classes.erase(it);
            return true;
        }
    }
    //otherwise, student is not in the class
    return false;
}

void Student::setName(std::string m_name) {
    name = m_name;
}
void Student::setID(int m_ID) {
    ID = m_ID;
}
int Student::getID() {
    return ID;
}
std::string Student::getName() {
    return name;
}
std::vector<Class*>& Student::getClasses() {
    return classes;
}
int Student::getResidenceHallID() {
    return residenceHallID;
}
void Student::setResidenceHallID(int m_RHID) {
    residenceHallID = m_RHID;
}