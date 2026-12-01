//
// Created by Isabella on 11/29/2026.
//

#pragma once
#include <vector>
#include <string>
#include <unordered_map>


class Graph {
    //graph represented as an edge list
private:
    int num_edges;
    struct EdgeNode {
        int ID1;
        int ID2;
        std::string name1;
        std::string name2;
        int weight;
        bool closed;
        EdgeNode(int m_ID1, int m_ID2, std::string m_name1, std::string m_name2, int m_weight) {
            ID1 = m_ID1;
            ID2 = m_ID2;
            name1 = m_name1;
            name2 = m_name2;
            weight = m_weight;
            closed = false;
        }
        //helper function
        bool operator==(EdgeNode& other) {
            return ID1 == other.ID1 && ID2 == other.ID2 && name1 == other.name1 && name2 == other.name2;
        }
        bool operator<(EdgeNode& other) {
            return weight < other.weight;
        }
    };

    std::vector<EdgeNode> graph;

public:
    Graph();
    Graph(EdgeNode edge);
    bool addEdge(int m_ID1, int m_ID2, std::string m_name1, std::string m_name2, int m_weight);
    bool removeEdge(int m_ID1, int m_ID2);
    int getNumEdges();
    int getWeight(int ID1, int ID2);
    bool toggleRoad(int ID1, int ID2);
    bool getClosureStatus(int ID1, int ID2);

    bool connected(int ID1, int ID2);
    std::vector<int> getAdjacent(int from_id);

    //helper functions
    std::pair<std::unordered_map<int, int>, std::unordered_map<int, int>> dijkstra(int from_id);
    std::vector<EdgeNode>& getGraph();
};


