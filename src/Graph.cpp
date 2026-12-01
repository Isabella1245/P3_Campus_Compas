//
// Created by Isabella on 11/29/2026.
//

#include "Graph.h"

#include <iostream>
#include <ostream>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <climits>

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
            continue;
        }
    }
    graph.push_back(new_edge);
    num_edges++;
    return true;
}

bool Graph::removeEdge(int m_ID1, int m_ID2) {
    for (auto it = graph.begin(); it != graph.end(); ++it) {
        if ((it->ID1 == m_ID1 && it->ID2 == m_ID2) || (it->ID1 == m_ID2 && it->ID1 == m_ID1)) { //assuming map is undirected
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
        if ((edge.ID1 == m_ID1 && edge.ID2 == m_ID2) || (edge.ID1 == m_ID2 && edge.ID2 == m_ID1)) {
            return edge.weight;
        }
    }
    return -1;
}

bool Graph::toggleRoad(int ID1, int ID2) {
    //find the edge
    for (auto it = graph.begin(); it != graph.end(); ++it) {
        if ((it->ID1 == ID1 && it->ID2 == ID2) || (it->ID1 == ID2 && it->ID1 == ID1)) {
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
        if ((it->ID1 == ID1 && it->ID2 == ID2) || (it->ID1 == ID2 && it->ID1 == ID1)) {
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
        if ((it->ID1 == ID1 && it->ID2 == ID2) || (it->ID1 == ID2 && it->ID1 == ID1)) {
            //edge found
            if (it->closed) {
                return false; //edge is closed = not available
            }
            return true; //edge is open = available
        }
    }
    return false; //edge not found
}

//returns vector of location ids that trace the shortest path from the from_id to the to_id and the weight
// result = {{id1, weight1}, {id2, weight2}, ... {idn, weightn}
std::pair<std::unordered_map<int, int>, std::unordered_map<int, int>> Graph::dijkstra(int from_id) {
    //ideally i have a structure thats like a vector of arrays that have 3 slots, maybe a map of vectors is the ideal structure here?
    /*
     TO,DISTANCE,FROM
     ex: shortest path from A to all nodes B, C, D, E, F
     A,A,0
     B,A,2
     C,B,3
     D,F,2
     E,C,4
     F,A,1
     so in a way i guess this is a vector of edge nodes?
     that could be the ideal return structure i guess.
     */

    /*
     1. what i want to do is start with all nodes unvisited
     2. visit the starting node
     3. get all adjacent nodes and save them and their weights to a partially visited vector
     4. find the element in partially visited with the smallest weight. this current node gets moved to visited along with its weight.
     5. get the neighbors of current node, calculate their weights (current node weight + weight of path to adjacent node). if one of these nodes is already in partially visited and the new calculated weight is smaller, update it
     6. repeat 4-5 until all nodes are visited
     */
    // Stores {distance, node_id} for our priority queue (min-heap)
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> partially_visited;
    std::unordered_map<int, int> distances;
    std::unordered_map<int, int> previous;
    std::unordered_map<int, bool> visited;

    //initialize starting node
    distances[from_id] = 0;
    partially_visited.push({0, from_id});

    while (!partially_visited.empty()) {
        //get the current element with the smallest weight in partially visitied
        int current_dist = partially_visited.top().first;
        int current_node = partially_visited.top().second;
        partially_visited.pop();

        if (visited[current_node]) {
            continue; //skip if already in there
        }
        //visit the node
        visited[current_node] = true;

        std::vector<int> adj_nodes = getAdjacent(current_node);

        for (int neighbor : adj_nodes) {
            if (visited[neighbor]) {
                continue;
                //skip if already visited
            }
            //calculate the weight
            int weight = 0;
            for (auto& edge : graph) {
                if (!edge.closed) {
                    if ((edge.ID1 == current_node && edge.ID2 == neighbor) || (edge.ID2 == current_node && edge.ID1 == neighbor)) {
                        weight = edge.weight;
                        break;
                    }
                }
            }
            int new_weight = current_dist + weight;

            //update weights if a shorter path is found
            if (distances.find(neighbor) == distances.end() || new_weight < distances[neighbor]) {
                distances[neighbor] = new_weight;
                previous[neighbor] = current_node;
                partially_visited.emplace(new_weight, neighbor);
            }
        }
    }
    return {distances, previous};
}

std::vector<int> Graph::getAdjacent(int from_id) {
    std::vector<int> result;
    for (auto& edge : graph) {
        if (edge.ID1 == from_id && !edge.closed) {
            result.push_back(edge.ID2);
            continue;
        }
        if (edge.ID2 == from_id && !edge.closed) {
            result.push_back(edge.ID1);
            continue;
        }
    }
    return result;
}
