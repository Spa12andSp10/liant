#include "Node.h"


void Node::addNeighbour(Node* neighbour, double weight) {
    if (neighbour && neighbour != this) {
        neighbours.insert(neighbour);
        setWeight(neighbour, weight);
    }
}

void Node::removeNeighbour(Node* neighbour) {
    if (neighbour) {
        neighbours.erase(neighbour);
        weights.erase(neighbour);
    }
}

void Node::setWeight(Node* neighbour, double weight) {
    if (neighbour && neighbour != this) {
        weights[neighbour] = weight;
    }
}

double Node::getWeight(Node* neighbour) {
    if (!neighbour || neighbour == this) return -1;
    
    auto it = weights.find(neighbour);
    if (it != weights.end())
        return it->second;
    return -1;
}