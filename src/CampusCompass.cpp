#include "CampusCompass.h"

#include <algorithm>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_set>
#include <functional>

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
    //student cant have more than 6 classes
    if (m_classes.size() > 6) {
        return false;
    }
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

int CampusCompass::removeClass(std::string target_code) {
    //first find the class
    int result = 0;
    for (auto it = classes.begin(); it != classes.end(); ++it) {
        if ((*it)->getCode() == target_code) {
            //class found, first remove it from each student's schedule
            std::vector<int> ids;
            for (auto s : students) {
                ids.push_back(s->getID());
            }
            for (auto id : ids) {
                bool removal_success = dropClass(id, target_code);
                if (removal_success) {
                    result += 1;
                }
            }
            //the remove the class
            Class* temp_class = *it;
            classes.erase(it);
            delete temp_class;
            return result;
        }
    }
    //class not found
    return 0;
    //supposed to print unsuccessful if class not found or no students are enrolled, so returning 0 as the result is valid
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

std::pair<bool, std::vector<int>> CampusCompass::printShortestEdges(int target_id) {
    //find student
    bool success = false;
    std::vector<int> times;

    for (auto s : students) {
        if (s->getID() == target_id) {
            //student found
            int resID = s->getResidenceHallID();
            auto dijkstra_result = graph.dijkstra(resID);
            const auto& distance = dijkstra_result.first;
            //const auto& previous = dijkstra_result.second;

            //get student's classes and sort alphabetically
            std::vector<Class> student_classes;
            for (auto c : s->getClasses()) {
                student_classes.push_back(*c);
            }
            std::sort(student_classes.begin(), student_classes.end());

            std::cout << "Time For Shortest Edges: " << s->getName() << std::endl;
            for (auto c : student_classes) {
                if (distance.find(c.getLocID()) == distance.end()) {
                    std::cout << c.getCode() << ": -1" << std::endl;
                    times.push_back(-1);
                } else {
                    std::cout << c.getCode() << ": " << distance.at(c.getLocID()) << std::endl;
                    times.push_back(distance.at(c.getLocID()));
                }
            }
            success = true;
            return {success, times};

        }
    }
    //student not found
    return {success, times};
}

bool CampusCompass::printStudentZone(int target_id) {
    //find student
    for (auto s : students) {
        if (s->getID() == target_id) {
            //student found
            int from_id = s->getResidenceHallID();
            auto dijkstra_result = graph.dijkstra(from_id);
            auto& distance = dijkstra_result.first;
            auto& previous = dijkstra_result.second;

            //get student's classes
            std::vector<Class> student_classes;
            for (auto c : s->getClasses()) {
                student_classes.push_back(*c);
            }

            //for each class, get shortest path and add its nodes to a set so theres no duplicates
            std::unordered_set<int> sub_graph_nodes;
            for (auto c : student_classes) {
                for (auto id : getPathTo(c.getLocID(), from_id, previous, distance)) {
                    sub_graph_nodes.insert(id);
                }
            }

            //build sub-graph
            Graph sub_graph;
            for (auto edge : graph.getGraph()) {
                //if both nodes in an edge are in the subgraph nodes and that edge is open, then add it to the subgraph
                if (!edge.closed) {
                    if ((sub_graph_nodes.find(edge.ID1) != sub_graph_nodes.end()) && (sub_graph_nodes.find(edge.ID2) != sub_graph_nodes.end())) {
                        sub_graph.addEdge(edge.ID1, edge.ID2, edge.name1, edge.name2, edge.weight);
                    }
                }
            }

            //get mst of sub-graph using kruskals algorithm
            //sort the edge list
            std::sort(sub_graph.getGraph().begin(), sub_graph.getGraph().end());


            //keep track of roots for cycling
            std::unordered_map<int, int> parent_nodes;
            for (int node_id : sub_graph_nodes) {
                parent_nodes[node_id] = node_id;
            }

            //decided to use a lambda to recursively track the root of a node
            std::function<int(int)> find_root = [&](int node_id) {
                if (parent_nodes.at(node_id) == node_id) {
                    return node_id;
                } return find_root(parent_nodes[node_id]);
            };

            int total_cost = 0;
            size_t edges_used = 0;

            for (auto edge : sub_graph.getGraph()) {
                int id1 = edge.ID1;
                int id2 = edge.ID2;
                int root1 = find_root(id1);
                int root2 = find_root(id2);
                //check if there is a cycle by verifying the root of each node is not the same
                if (root1 != root2) {
                    parent_nodes[root2] = root1;
                    total_cost += edge.weight;
                    edges_used++;
                    if (edges_used == sub_graph_nodes.size() - 1) {
                        break; //mst will always have N-1 edges where N is total number of nodes
                    }
                }
            }
            std::cout << "Student Zone Cost For " << s->getName() << ": " << total_cost << std::endl;
            return true;
        }
    }
    //student not found
    return false;
}

std::vector<int> CampusCompass::getPathTo(int to_id, int from_id, std::unordered_map<int, int>& previous, std::unordered_map<int, int>& distances) {
    //if to and from are the same node
    if (to_id == from_id) {
        return {};
    }
    //verify the node is reachable
    if (distances.find(to_id) == distances.end()) {
        return {};
    }
    std::vector<int> path;
    //build the path in reverse because the dijkstra algorithm provides records of previous nodes
    int current_node = to_id; //start from the end

    //iterate through the dijkstra result backwards to build the path
    while (current_node != from_id && previous.find(current_node) != previous.end()) {
        path.push_back(current_node);
        current_node = previous.at(current_node);
    }
    path.push_back(from_id); //finally add the starting node and then reverse the list
    std::reverse(path.begin(), path.end());
    return path;
}

bool CampusCompass::ParseCommand(std::string& commandline) {
    // do whatever regex you need to parse validity
    // hint: return a boolean for validation when testing. For example:
    const std::vector<std::string> validCommands = {"insert", "remove", "dropClass", "replaceClass", "removeClass", "toggleEdgesClosure", "checkEdgeStatus", "isConnected", "printShortestEdges", "printStudentZone"};
    std::vector<std::string> args = splitString(commandline, ' ');

    if (args.empty()) { //no arguments
        return false;
    }

    std::string task = args[0];
    size_t command = 0;
    bool valid_command = false;
    for (command = 0; command < validCommands.size(); command++) {
        if (task == validCommands[command]) {
            valid_command = true;
            break;
        }
    }
    if (!valid_command) {
        std::cout << "unsuccessful" << std::endl;
        return false;
    }
    switch (command) {
        case 0: {
            // insert NAME ID RES_ID N CLASSCODE_1 ... CLASSCODE_N
            if (args.size() < 6) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            std::string name = args[1];
            int ID, RES_ID;
            try {
                ID = std::stoi(args[2]);
                RES_ID = std::stoi(args[3]);
                //N = std::stoi(args[4]);
            } catch (const std::exception& e) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            //verify ID
            std::string verify_ID = std::to_string(ID);
            if (verify_ID.length() != 8) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            std::string valid_nums = "0123456789";
            for (auto c : verify_ID) {
                if (valid_nums.find(c) == std::string::npos) {
                    std::cout << "unsuccessful" << std::endl;
                    return false;
                }
            }
            //verify name
            std::string valid_name_characters = "ABCDEFGHIJKMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz ";
            for (auto c : name) {
                if (valid_name_characters.find(c) == std::string::npos) {
                    std::cout << "unsuccessful" << std::endl;
                    return false;
                }
            }

            std::vector<Class*> new_classes;
            for (size_t i = 5; i < args.size(); i++) {
                bool found = false;
                for (auto c : classes) {
                    if (c->getCode() == args[i]) {
                        found = true;
                        new_classes.push_back(c);
                        break;
                    }
                }
                if (!found) {
                    std::cout << "unsuccessful" << std::endl;
                    return false;
                }
            }
            Student student(name, ID, RES_ID);
            bool success =  insert(student, RES_ID, new_classes);
            if (success) {
                std::cout << "successful" << std::endl;
            } else {
                std::cout << "unsuccessful" << std::endl;
            }
            return success;
            break;
        } case 1: {
            // remove ID
            if (args.size() < 2) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            int id;
            try {
                id = std::stoi(args[1]);
            } catch (const std::exception& e) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            bool success = remove(id);
            if (success) {
                std::cout << "successful" << std::endl;
            } else {
                std::cout << "unsuccessful" << std::endl;
            }
            return success;
            break;
        } case 2: {
            // dropClass ID CLASSCODE
            if (args.size() < 3) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            int id;
            try {
                id = std::stoi(args[1]);
            } catch (const std::exception& e) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            std::string class_code = args[2];
            bool success = dropClass(id, class_code);
            if (success) {
                std::cout << "successful" << std::endl;
            } else {
                std::cout << "unsuccessful" << std::endl;
            }
            return success;
            break;
        } case 3: {
            // replaceClass ID OLD_CLASSCODE NEW_CLASSCODE
            if (args.size() < 4) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            int id;
            try {
                id = std::stoi(args[1]);
            } catch (const std::exception& e) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            std::string old_class_code = args[2];
            std::string new_class_code = args[3];
            bool success = replaceClass(id, old_class_code, new_class_code);
            if (success) {
                std::cout << "successful" << std::endl;
            } else {
                std::cout << "unsuccessful" << std::endl;
            }
            return success;
            break;
        } case 4: {
            // removeClass CLASSCODE
            if (args.size() < 2) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            std::string class_code = args[1];
            int success = removeClass(class_code);
            if (success < 1) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            } else {
                std::cout << success << std::endl;
                return true;
            }
            break;
        } case 5: {
            // toggleEdgesClosure N LOC_1A LOC_1B ... LOC_NA LOC_NB
            if (args.size() < 4) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            std::vector<std::pair<int, int>> edges;
            for (size_t i = 2; i < args.size(); i+=2) { //increment by 2 since edges are in pairs
                int id1, id2;
                try {
                    id1 = std::stoi(args[i]);
                    id2 = std::stoi(args[i+1]);
                } catch (const std::exception& e) {
                    std::cout << "unsuccessful" << std::endl;
                    return false;
                }
                edges.push_back({id1, id2});
            }
            bool success = toggleEdgesClosure(edges);
            if (success) {
                std::cout << "successful" << std::endl;
            } else {
                std::cout << "unsuccessful" << std::endl;
            }
            return success;
            break;
        } case 6: {
            // checkEdgeStatus LOC_1 LOC_2
            if (args.size() < 3) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            int loc1, loc2;
            try {
                loc1 = std::stoi(args[1]);
                loc2 = std::stoi(args[2]);
            } catch (const std::exception& e) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            bool success = checkEdgeStatus({loc1, loc2});
            return success;
            break;
        } case 7: {
            // isConnected LOC_1 LOC_2
            if (args.size() < 3) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            int loc1, loc2;
            try {
                loc1 = std::stoi(args[1]);
                loc2 = std::stoi(args[2]);
            } catch (const std::exception& e) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            bool success = isConnected({loc1, loc2});
            if (success) {
                std::cout << "successful" << std::endl;
            } else {
                std::cout << "unsuccessful" << std::endl;
            }
            return success;
            break;
        } case 8: {
            // printShortestEdges ID
            if (args.size() < 2) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            int id;
            try {
                id = std::stoi(args[1]);
            } catch (const std::exception& e) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            bool success = printShortestEdges(id).first;
            if (!success) {
                std::cout << "unsuccessful" << std::endl;
            }
            return success;
            break;
        } case 9: {
            // printStudentZone ID
            if (args.size() < 2) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            int id;
            try {
                id = std::stoi(args[1]);
            } catch (const std::exception& e) {
                std::cout << "unsuccessful" << std::endl;
                return false;
            }
            bool success = printStudentZone(id);
            if (!success) {
                std::cout << "unsuccessful" << std::endl;
            }
            return success;
            break;
        } default: {
            //not a valid command
            std::cout << "unsuccessful" << std::endl;
            return false;
            break;
        }
    }
    return false;
}

std::vector<std::string> CampusCompass::splitString(std::string& str, char delimiter) {
    std::vector<std::string> result;
    std::string current = "";
    bool inside_quotes = false;
    //parsing to be aware of quotes
    for (size_t i = 0; i < str.length(); ++i) {
        char c = str[i];
        if (c == '"') {
            inside_quotes = !inside_quotes;
        }
        else if (c == delimiter && !inside_quotes) {
            if (!current.empty()) {
                result.push_back(current);
                current = "";
            }
        }
        else {
            current += c;
        }
    }
    if (!current.empty()) {
        result.push_back(current);
    }
    return result;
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