//
// Created by Isabella on 11/29/2026.
//
#pragma once
#include <string>
#include <vector>
// #include "Class.h"
//bidirectional relationship with Class.h
class Class;


class Student {
private:
    std::string name;
    int ID;
    std::vector<Class*> classes;

public:
    Student();
    //the residence location is technically going to be treated like a class
    int residenceHallID;
    Student(std::string m_name, int m_ID, int m_RHID);
    bool addClass(Class* m_Class);
    bool removeClass(Class* m_Class);

    //setters/getters
    void setName(std::string m_name);
    void setID(int m_ID);
    int getID();
    std::string getName();
    std::vector<Class*>& getClasses();
    void setResidenceHallID(int m_RHID);
    int getResidenceHallID();

    //helper
    bool operator==(Student other) {
        return ID == other.ID;
    }
    // bool sameID(Student other) {
    //     return ID == other.ID;
    // }
};


