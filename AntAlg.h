#ifndef _ANTALG_H
#define _ANTALG_H

#include "Graph.h"
#include <cstdlib>
#include <cmath>
#include <fstream>
#include <map>
#include <vector>

class PheromoneManager;

class Ant {
    std::vector<int> visited;
    std::set<int> unvisited;
    int currentNode;
    
public:
    Ant(int startNode, std::set<int> nodes);
    std::vector<std::pair<int, double>> calcProbs(double alpha, double beta, PheromoneManager* phm, const Graph& graph);
    std::vector<int> getTour() const;
    double getTourLength(const Graph& graph) const;
    std::set<int> getUnvisited() const;
    int chooseNode(const std::vector<std::pair<int, double>>& probs);
    void move(int chosen, const Graph& graph);
};

class PheromoneManager {
    std::vector<std::vector<double>> pheromones;
    double evRate;
public:
    PheromoneManager(double evr, int n);
    void depPheromone(int start_id, int end_id, double amount);
    double getPheromone(int start_id, int end_id) const;
    double getFromTour(std::vector<int> tour) const;
    void updateFromAnt(Ant* ant, const Graph& graph, double Q);
    void updateFromAnts(std::vector<Ant*> ants, const Graph& graph, double Q);
    void evaporate();
};

class AntAlgorithm {
    Graph graph;
    double alpha;
    double beta;
    double Q;
    double evaporationRate;
    int antsCount;
    std::vector<Ant*> createAnts();
    void deleteAnts(std::vector<Ant*> ants);
    
public:
    AntAlgorithm(const Graph& g, std::string cfgFileName);
    std::pair<std::vector<int>, double> ShortestHamiltonLoop();
};

// Исключения 
class AntException {
public:
    std::string message;
    AntException(const std::string& msg) : message(msg) {}
};

class AntAlgorithmException {
public:
    std::string message;
    AntAlgorithmException(const std::string& msg) : message(msg) {}
};

class PheromoneException {
public:
    std::string message;
    PheromoneException(const std::string& msg) : message(msg) {}
};

class NotFindHamiltonLoopException {
public:
    std::string message;
    NotFindHamiltonLoopException(const std::string& msg) : message(msg) {}
};

#endif