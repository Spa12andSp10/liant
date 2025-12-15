#ifndef _GRAPH_H
#define _GRAPH_H

#include <set>
#include <string>
#include <queue>
#include <fstream>
#include <vector>
#include "Node.h"

const bool NOT_ORIENTED_EDGE = false;

class Graph {
    std::set<Node*> nodes;
    int nextId = 0;
public:
    Graph() = default;
    Graph(const char* file_name, bool isWeighed = true, bool isOriented = true);
    void addNode(Node* node);
    void removeNode(Node* node);
    void addEdge(Node* begin, Node* end, double weight, bool isOriented = true);
    void addEdge(const std::string& begin, const std::string& end, double weight, bool isOriented = true);
    void removeEdge(Node* begin, Node* end);
    std::set<Node*>::const_iterator begin() const { return nodes.begin(); }
    std::set<Node*>::const_iterator end() const { return nodes.end(); }
    Node* getNode(const std::string& name) const;
    Node* getNode(const int id) const;
    int getNextId() { return nextId++; }
    double getWeightBetween(int nodeId1, int nodeId2) const;
    std::set<Node*> getNodes() const { return nodes; }
    void writeToFile(const char* file_name) const;
};

class GraphException {};
#endif