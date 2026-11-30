//
// Created by Isabella on 11/29/2026.
//

#include "Graph.h"

#include <iostream>
#include <ostream>

Graph::Graph() {
    num_edges = 0;
}

Graph::Graph(EdgeNode edge) {
    graph.push_back(edge);
    num_edges = 1;
}

bool Graph::addEdge(int m_ID1, int m_ID2, std::string m_name1, std::string m_name2, int m_weight) {
    EdgeNode new_edge(m_ID1, m_ID2, m_name1, m_name2, m_weight);
    for (auto& edge : graph) {
        if (edge == new_edge) { //the == operator should be overloaded
            //skip for now, edge is already in the graph
            return false;
        }
    }
    graph.push_back(new_edge);
    num_edges++;
    return true;
}

bool Graph::removeEdge(int m_ID1, int m_ID2) {
    for (auto it = graph.begin(); it != graph.end(); ++it) {
        if (it->ID1 == m_ID1 && it->ID2 == m_ID2) {
            graph.erase(it);
            num_edges--;
            return true;
        }
    }
    return false;
}

int Graph::getNumEdges() {
    return num_edges;
}

int Graph::getWeight(int m_ID1, int m_ID2) {
    for (auto& edge : graph) {
        if (edge.ID1 == m_ID1 && edge.ID2 == m_ID2) {
            return edge.weight;
        }
    }
    return -1;
}

bool Graph::toggleRoad(int ID1, int ID2) {
    //find the edge
    for (auto it = graph.begin(); it != graph.end(); ++it) {
        if (it->ID1 == ID1 && it->ID2 == ID2) {
            //edge found
            it->closed = !it->closed;
            // std::cout << "successful" << std::endl;
            return true;
        }
    }
    //edge not found
    // std::cout << "unsuccessful" << std::endl;
    return false;
}

bool Graph::getClosureStatus(int ID1, int ID2) {
    //find the edge
    for (auto it = graph.begin(); it != graph.end(); ++it) {
        if (it->ID1 == ID1 && it->ID2 == ID2) {
            //edge found
            if (it->closed) {
                std::cout << "closed" << std::endl;
            } else {
                std::cout << "open" << std::endl;
            }
            return true;
        }
    }
    //edge not found
    std::cout << "DNE" << std::endl;
    return false;
}

bool Graph::connected(int ID1, int ID2) {
    for (auto it = graph.begin(); it != graph.end(); ++it) {
        if (it->ID1 == ID1 && it->ID2 == ID2) {
            //edge found
            if (it->closed) {
                return false; //edge is closed = not available
            }
            return true; //edge is open = available
        }
    }
    return false; //edge not found
}