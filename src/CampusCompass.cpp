#include "CampusCompass.h"

#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

CampusCompass::CampusCompass() {
    // initialize your object
    num_students = 0;
}

CampusCompass::CampusCompass(const string &edges_filepath, const string &classes_filepath) {
    ParseCSV(edges_filepath, classes_filepath);
    num_students = 0;
}
bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {
    // return boolean based on whether parsing was successful or not
    //first, parse the classes
    auto raw_classes = readCSV(classes_filepath);
    //for each row in the raw classes vector, initialize a class
    if (!raw_classes.empty()) {
        raw_classes.erase(raw_classes.begin());
    }

    for (auto line : raw_classes) {
        if (line.size() < 2) {
            continue;
        }

        Class* new_class = new Class();
        new_class->setCode(line.at(0));
        new_class->setLocID(std::stoi(line.at(1)));
        classes.push_back(new_class);
    }

    //second, parse the edges and generate the graph
    auto raw_edges = readCSV(edges_filepath);
    if (!raw_edges.empty()) {
        raw_edges.erase(raw_edges.begin());
    }
    //for each row (edge) in the raw graph vector, add it to the graph
    for (auto line : raw_edges) {
        if (line.size() < 5) {
            continue;
        }

        graph.addEdge(std::stoi(line.at(0)), std::stoi(line.at(1)), line.at(2), line.at(3), std::stoi(line.at(4)));
    }
    return true;
}

bool CampusCompass::insert(Student& student, int RHID, std::vector<Class*>& m_classes) {
    //check if student already exists
    for (auto& s : students) {
        if (student == *s) {
            //student ID is not unique (student already exists)
            // std::cout << "unsuccessful" << std::endl;
            return false;
        }
    }
    //otherwise, proceed with adding the student to the roster of classes
    Student* new_student = new Student(student);
    new_student->setResidenceHallID(RHID);

    for (auto c : m_classes) {
        new_student->addClass(c);
    }

    students.push_back(new_student);
    num_students++;

    // std::cout << "successful" << std::endl;
    return true;
}

bool CampusCompass::remove(int target_ID) {
    //first, find if the student exists:
    for (auto it = students.begin(); it != students.end(); ++it) {
        if (target_ID == (*it)->getID()) {
            //student found, must delete them from list of students, as well as from all the class rosters they are part of
            Student* target = *it;

            //remove student from all class rosters first
            for (auto c : target->getClasses()) {
                c->removeStudent(target);
            }

            //delete the student
            delete target;
            students.erase(it);
            num_students--;

            // std::cout << "successful" << std::endl;
            return true;
        }
    }
    // std::cout << "unsuccessful" << std::endl;
    return false;
}

bool CampusCompass::dropClass(int target_ID, std::string target_code) {
    //first find the student, then delete the student from that class, then delete the class from that student
    for (auto s : students) {
        if (s->getID() == target_ID) {
            //student found. now find the class
            for (auto c : s->getClasses()) {
                if (c->getCode() == target_code) {
                    //class found
                    s->removeClass(c);
                    //check if student is still enrolled in any classes:
                    if (s->getClasses().size() < 1) {
                        //remove the student
                        remove(target_ID);
                    }
                    // std::cout << "successful" << std::endl;
                    return true;
                }
            }
            //class not found
            // std::cout << "unsuccessful" << std::endl;
            return false;
        }
    }
    //student not found
    // std::cout << "unsuccessful" << std::endl;
    return false;
}

bool CampusCompass::replaceClass(int target_ID, std::string target_old_code, std::string target_new_code) {
    //first find the student
    for (auto s : students) {
        if (s->getID() == target_ID) {
            //student found, check to see if they are enrolled in new class or not enrolled in old class
            bool oldClassFound = false;
            for (auto c : s->getClasses()) {
                if (c->getCode() == target_new_code) {
                    //student already in new class or not in old class
                    return false;
                }
                if (c->getCode() == target_old_code) {
                    //student is enrolled in the old class
                    oldClassFound = true;
                }
            }
            if (!oldClassFound) {
                //student not enrolled in the old class
                return false;
            }
            //check if the new class exists and add it
            bool newClassFound = false;
            for (auto c : classes) {
                if (c->getCode() == target_new_code) {
                    s->addClass(c);
                    newClassFound = true;
                    break;
                }
            }
            //did not find new class
            if (!newClassFound) {
                return false;
            }

            //drop the old class
            for (auto c : s->getClasses()) {
                if (c->getCode() == target_old_code) {
                    s->removeClass(c);
                    break;
                }
            }
            return true;

        }
    }
    //student not found
    return false;
}



bool CampusCompass::toggleEdgesClosure(std::vector<std::pair<int, int>>& edges) {
    for (auto it = edges.begin(); it != edges.end(); ++it) {
        //for each pair of edges:
        bool success = graph.toggleRoad(it->first, it->second);
        if (!success) {
            std::cout << "error occured while toggling road closures" << std::endl;
            return false;
        }
    }
    return true;
}

bool CampusCompass::checkEdgeStatus(std::pair<int, int> edge) {
    return graph.getClosureStatus(edge.first, edge.second);
}

bool CampusCompass::isConnected(std::pair<int, int> edge) {
    bool success = graph.connected(edge.first, edge.second);
    if (success) {
        // std::cout << "successful" << std::endl;
    } else {
        // std::cout << "unsuccessful" << std::endl;
    }
    return success;
}

bool CampusCompass::ParseCommand(const string &command) {
    // do whatever regex you need to parse validity
    // hint: return a boolean for validation when testing. For example:
    bool is_valid = true; // replace with your actual validity checking

    return is_valid;
}

int CampusCompass::getNumStudents() {
    return num_students;
}
int CampusCompass::getNumClasses() {
    return classes.size();
}
std::vector<Class*>& CampusCompass::getClasses() {
    return classes;
}
int CampusCompass::getNumEdges() {
    return graph.getNumEdges();
}

//source: https://medium.com/@ryan_forrester_/reading-csv-files-in-c-how-to-guide-35030eb378ad
std::vector<std::vector<std::string>> CampusCompass::readCSV(const std::string& filename) {
    std::vector<std::vector<std::string>> data;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Error opening file: " << filename << std::endl;
        return data;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::vector<std::string> row;
        std::stringstream ss(line);
        std::string token;
        while (std::getline(ss, token, ',')) {
            if (!token.empty() && token.back() == '\r') {
                token.pop_back();
            }
            row.push_back(token);
        }
        data.push_back(row);
    }
    file.close();
    return data;
}

CampusCompass::~CampusCompass() {
    // Clean up all dynamically allocated students
    for (auto s : students) {
        delete s;
    }
    students.clear();

    // Clean up all dynamically allocated classes
    for (auto c : classes) {
        delete c;
    }
    classes.clear();
}