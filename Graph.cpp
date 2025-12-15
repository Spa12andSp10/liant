#include "Graph.h"
#include "Node.h"
void Graph::addNode(Node* node) {
    nodes.insert(node);
}

void Graph::removeNode(Node* node) {
    if (!node) return;
    for (Node* n : nodes) {
        n->removeNeighbour(node);
    }
    nodes.erase(node);
    delete node;
}

void Graph::addEdge(Node* begin, Node* end, double weight, bool isOriented) {
    if (nodes.find(begin) == nodes.end() || nodes.find(end) == nodes.end()) return;
    begin->addNeighbour(end, weight);
    if (!isOriented) {
        end->addNeighbour(begin, weight);
    }
}

void Graph::addEdge(const std::string& begin, const std::string& end, double weight, bool isOriented) {
    Node* beginNode = getNode(begin);
    Node* endNode = getNode(end);
    if (!beginNode) {
        beginNode = new Node(begin, getNextId());
        addNode(beginNode);
    }
    if (!endNode) {
        endNode = new Node(end, getNextId());
        addNode(endNode);
    }
    addEdge(beginNode, endNode, weight, isOriented);
}

void Graph::removeEdge(Node* begin, Node* end) {
    if (nodes.find(begin) == nodes.end() || nodes.find(end) == nodes.end()) return;
    begin->removeNeighbour(end);
}

void Graph::writeToFile(const char* file_name) const {
    std::ofstream file(file_name);
    if (!file.is_open()) {
        throw GraphException();
    }
    file << "Source\tTarget\n";
    std::set<std::string> writtenEdges;
    for (std::set<Node*>::const_iterator node_it = nodes.begin(); node_it != nodes.end(); ++node_it) {
        Node* node = *node_it;
        for (std::set<Node*>::const_iterator nb_it = node->neighbours.begin(); nb_it != node->neighbours.end(); ++nb_it) {
            Node* neighbor = *nb_it;
            std::string edge = node->getName() + "\t" + neighbor->getName();
            std::string reverseEdge = neighbor->getName() + "\t" + node->getName();
            if (writtenEdges.find(edge) == writtenEdges.end() &&
                writtenEdges.find(reverseEdge) == writtenEdges.end()) {
                file << edge << "\n";
                writtenEdges.insert(edge);
            }
        }
    }
}

Graph::Graph(const char* file_name, bool isWeighed, bool isOriented) {
    std::ifstream file(file_name);
    if (!file.is_open()) {
        throw GraphException();
    }
    
    std::string line;
    std::getline(file, line);
    
    std::string source, target;
    if (isWeighed) {
        double weight;
        if (isOriented) {
            while (file >> source >> target >> weight) {
                addEdge(source, target, weight);
            }
        }
        else {
            while (file >> source >> target >> weight) {
                addEdge(source, target, weight);
                addEdge(target, source, weight);
            }
        }
    }
    else {
        int weight = 0;
        if (isOriented) {
            while (file >> source >> target) {
                addEdge(source, target, weight);
            }
        }
        else {
            while (file >> source >> target) {
                addEdge(source, target, weight);
                addEdge(target, source, weight);
            }
        }
    }
}

Node* Graph::getNode(const std::string& name) const {
    for (std::set<Node*>::const_iterator it = nodes.begin(); it != nodes.end(); ++it) {
        if ((*it)->getName() == name) return *it;
    }
    return nullptr;
}

Node* Graph::getNode(int id) const {
    for (std::set<Node*>::const_iterator it = nodes.begin(); it != nodes.end(); ++it) {
        if ((*it)->getId() == id) return *it;
    }
    return nullptr;
}

double Graph::getWeightBetween(int nodeId1, int nodeId2) const {
    Node* node1 = getNode(nodeId1);
    Node* node2 = getNode(nodeId2);
    if (node1 && node2) {
        return node1->getWeight(node2);
    }
    else {
        return -1;
    }
}