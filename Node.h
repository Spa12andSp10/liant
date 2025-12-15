#ifndef _NODE_H
#define _NODE_H
#include <set>
#include <string>
#include <map>
class Node {
    std::string name;
    std::set<Node*> neighbours;
    std::map<Node*, double> weights;
    int id;
    void addNeighbour(Node* neighbour, double weight);
    void removeNeighbour(Node* neighbour);
public:
    Node(const std::string& aname, int aid) : name(aname), id(aid) {}
    const std::string& getName() const { return name; }
    const int getId() const { return id; }
    void setWeight(Node* neighbour, double weight);
    double getWeight(Node* neighbour);
    std::set<Node*> getNeighbours() const { return neighbours; }
    std::set<Node*>::const_iterator nb_begin() const { return neighbours.begin(); }
    std::set<Node*>::const_iterator nb_end() const { return neighbours.end(); }
    friend class Graph;
};
#endif