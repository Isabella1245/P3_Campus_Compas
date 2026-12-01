#pragma once
#include <string>
#include <vector>
#include "Graph.h"
#include "Student.h"
#include "Class.h"

using namespace std;

class CampusCompass {
private:
    // Think about what member variables you need to initialize
    // perhaps some graph representation?

    Graph graph; //this will be the graph of all locations, their codes, their locations and how far they are from other classes, represented as an edgelist
    vector<Student*> students; //this is the list of all students that exist, each has their list of classes they are enrolled in
    vector<Class*> classes; //this is the list of all the classes that exist with locations, each has their list of students that are enrolled
    int num_students;

public:
    // Think about what helper functions you will need in the algorithm
    CampusCompass(); // constructor
    CampusCompass(const string &edges_filepath, const string &classes_filepath);
    ~CampusCompass();
    bool ParseCSV(const string &edges_filepath, const string &classes_filepath);
    //TODO
    bool ParseCommand(string &command);

    bool insert(Student& student, int RHID, std::vector<Class*>& classes);
    bool remove(int target_ID);
    bool dropClass(int target_ID, std::string target_code);
    bool replaceClass(int target_ID, std::string target_old_code, std::string target_new_code);
    int removeClass(std::string target_code);
    bool toggleEdgesClosure(std::vector<std::pair<int, int>>& edges);
    bool checkEdgeStatus(std::pair<int, int> edge);
    bool isConnected(std::pair<int, int> edge);
    //bool printShortestEdges(int target_id);
    std::pair<bool, std::vector<int>> printShortestEdges(int target_id);
    bool printStudentZone(int target_id);
    //maybe
    bool verifySchedule(Student& student);

    //helpers
    //this should read a csv and return a vector of each line in the csv, and each line is represented as a vector of tokens
    std::vector<std::vector<std::string>> readCSV(const std::string& filename);
    int getNumStudents();
    int getNumClasses();
    std::vector<Class*>& getClasses();
    int getNumEdges();
    std::vector<std::string> splitString(std::string& str, char delimiter);
    std::vector<int> getPathTo(int to_id, int from_id, std::unordered_map<int, int>& previous, std::unordered_map<int, int>& distances);
};
