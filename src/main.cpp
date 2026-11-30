#include <iostream>

#include "CampusCompass.h"
#include "Student.h"
#include "Class.h"

using namespace std;

int main() {
    // initialize your main project object
    CampusCompass compass = CampusCompass("data/edges.csv", "data/classes.csv");

    // ingest CSV data
    // compass.ParseCSV("data/edges.csv", "data/classes.csv");
    std::cout << compass.getNumClasses() << std::endl;
    std::cout << compass.getNumEdges() << std::endl;

    std::vector<Class*>& classes = compass.getClasses();
    std::vector<Class*> testClasses = {classes.at(0), classes.at(1), classes.at(2)};

    Student temp1 = Student("hamster1", 1, 1);
    Student temp2("hamster2", 100, 1);
    Student temp3("hamster3", 1, 1);

    compass.insert(temp1, temp1.getResidenceHallID(), testClasses);
    compass.insert(temp2, temp2.getResidenceHallID(), testClasses);
    compass.insert(temp3, temp3.getResidenceHallID(), testClasses);

    std::cout << compass.getNumStudents() << std::endl;

    compass.remove(1);
    compass.remove(2);
    compass.remove(3);

    std::cout << compass.getNumStudents() << std::endl;

    std::cout << "TOGGLING ROAD CLOSURES" << std::endl;

    std::vector<std::pair<int, int>> edges = {{1, 2}, {2, 50}, {3, 5}, {4, 5}};
    compass.toggleEdgesClosure(edges);
    compass.checkEdgeStatus({1, 2});
    compass.checkEdgeStatus({1, 1});
    compass.checkEdgeStatus({1, 50});

    std::cout << "CHECKING CONNECTEDNESS" << std::endl;

    compass.isConnected({1, 2});
    compass.isConnected({1, 1});
    compass.isConnected({1, 50});

    std::cout << "REINSERTING STUDENTS" << std::endl;

    compass.insert(temp1, temp1.getResidenceHallID(), testClasses);
    compass.insert(temp2, temp2.getResidenceHallID(), testClasses);
    compass.insert(temp3, temp3.getResidenceHallID(), testClasses);

    std::cout << "DROPPING CLASSES" << std::endl;

    compass.dropClass(1, "COP3502"); //should work
    compass.dropClass(1, "COL3502"); //invalid code
    compass.dropClass(5, "COP3502"); //invalid ID
    compass.dropClass(1, "COP3503");
    compass.dropClass(1, "COP3504"); //should delete user from database
    compass.dropClass(1, "COP3502"); //invalid ID (user deleted)

    //temp 2 should be left over

    compass.replaceClass(100, "COP3502", "CHM2095");
    //replace the first class and with the last class in the csv

    std::vector<Student*> students = classes.at(classes.size() - 1)->getStudents();
    for (auto s : students) {
        std::cout << s->getID() << std::endl;
    }


    // // the below is example code for parsing commandline input
    // int no_of_lines;
    // string command;
    // cin >> no_of_lines;
    // cin.ignore(); // ignore newline that first cin left over
    // for (int i = 0; i < no_of_lines; i++) {
    //     getline(cin, command);
    //
    //     // parse your commands however you see fit
    //     compass.ParseCommand(command);
    // }
}
