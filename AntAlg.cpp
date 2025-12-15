#include "AntAlg.h"
#include <iostream>
#include <algorithm>

PheromoneManager::PheromoneManager(double evr, int n) {
    evRate = evr;
    for (int i = 0; i < n; i++) {
        pheromones.push_back(std::vector<double>(n, 1.0));
    }
}

double PheromoneManager::getPheromone(int start_id, int end_id) const {
    return pheromones[start_id][end_id];
}

double PheromoneManager::getFromTour(std::vector<int> tour) const {
    double res = 0.0;
    for (int i = 0; i < tour.size() - 1; i++) {
        res += getPheromone(tour[i], tour[i + 1]);
    }
    res += getPheromone(tour.back(), tour.front());
    return res;
}

void PheromoneManager::depPheromone(int start_id, int end_id, double amount) {
    pheromones[start_id][end_id] += amount;
}

void PheromoneManager::evaporate() {
    for (int i = 0; i < pheromones.size(); ++i) {
        for (int j = 0; j < pheromones[i].size(); ++j) {
            pheromones[i][j] *= (1.0 - evRate);
        }
    }
}

void PheromoneManager::updateFromAnt(Ant* ant, const Graph& graph, double Q) {
    std::vector<int> tour = ant->getTour();
    double length = ant->getTourLength(graph);
    
    if (length <= 0 || tour.size() <= 1) return;
    
    double deposite = Q / length;
    for (int i = 0; i < tour.size() - 1; i++) {
        depPheromone(tour[i], tour[i + 1], deposite);
    }
    depPheromone(tour.back(), tour.front(), deposite);
}

void PheromoneManager::updateFromAnts(std::vector<Ant*> ants, const Graph& graph, double Q) {
    for (size_t i = 0; i < ants.size(); i++) {
        if (ants[i]->getUnvisited().empty()) {
            double length = ants[i]->getTourLength(graph);
            if (length < INFINITY) {
                updateFromAnt(ants[i], graph, Q);
            }
        }
    }
}

Ant::Ant(int startNode, std::set<int> nodes) {
    currentNode = startNode;
    for (int node : nodes) {
        unvisited.insert(node);
    }
    unvisited.erase(currentNode);
    visited.push_back(currentNode);
}

std::vector<int> Ant::getTour() const {
    return visited;
}

double Ant::getTourLength(const Graph& graph) const {
    if (visited.size() <= 1) return 0;
    
    double res = 0;
    for (size_t i = 0; i < visited.size() - 1; i++) {
        double weight = graph.getWeightBetween(visited[i], visited[i + 1]);
        if (weight <= 0) return INFINITY;
        res += weight;
    }
    double finalWeight = graph.getWeightBetween(visited.back(), visited.front());
    if (finalWeight <= 0) return INFINITY;
    res += finalWeight;
    return res;
}

std::set<int> Ant::getUnvisited() const {
    return unvisited;
}


std::vector<std::pair<int, double>> Ant::calcProbs(double alpha, double beta, PheromoneManager* phm, const Graph& graph) {
    std::vector<std::pair<int, double>> probabilities;
    double denom = 0;
    std::set<Node*> nbs = graph.getNode(currentNode)->getNeighbours();
    int cnt = 0;
    for (Node* n : nbs) {
        if (std::find(visited.begin(), visited.end(), n->getId()) != visited.end()) {
            ++cnt;
        }
    }
    if (cnt == nbs.size() && !unvisited.empty()) {
        throw NotFindHamiltonLoopException("Graph does not contain Hamilton's Loop. Node with name " + graph.getNode(currentNode)->getName() + " is deadlock.");
    }
    if (graph.getNode(currentNode)->getNeighbours().empty()) {
        throw NotFindHamiltonLoopException("Node with id" + std::to_string(currentNode) + " doesn't have neighbors");
    }
    for (int neighbor : unvisited) {
        double weight = graph.getWeightBetween(currentNode, neighbor);
        if (weight <= 0) continue;
        double pheromone = pow(phm->getPheromone(currentNode, neighbor), alpha);
        double heuristic = pow(1.0 / weight, beta);
        double probability = pheromone * heuristic;
        double exploration = 0.05 * ((double)rand() / RAND_MAX);
        probability += exploration;
        
        probabilities.emplace_back(neighbor, probability);
        denom += probability;
    }
    
    if (denom > 0) {
        for (auto& [node, prob] : probabilities) {
            prob /= denom;
        }
    }
    return probabilities;
}

int Ant::chooseNode(const std::vector<std::pair<int, double>>& probs) {
    if (probs.empty()) return -1;
    
    double rnum = (double)rand() / RAND_MAX;
    double cumulative = 0.0;
    
    for (const auto& [node, prob] : probs) {
        cumulative += prob;
        if (rnum <= cumulative) {
            return node;
        }
    }
    return probs.back().first;
}

void Ant::move(int chosen, const Graph& graph) {
    if (chosen == -1) {
        throw AntException("Chosen node is null");
    }
    if (unvisited.find(chosen) == unvisited.end()) {
        throw AntException("Node already visited or not allowed");
    }
    
    double weight = graph.getWeightBetween(currentNode, chosen);
    if (weight <= 0) {
        throw AntException("No connection between nodes");
    }

    visited.push_back(chosen);
    currentNode = chosen;
    unvisited.erase(currentNode);
}


AntAlgorithm::AntAlgorithm(const Graph& g, std::string cfgFileName) {
    graph = g;
    std::ifstream input(cfgFileName);
    if (!input.is_open()) {
        throw AntAlgorithmException("Cannot open configuration file");
    }
    input >> alpha;
    input >> beta;
    input >> evaporationRate;
    input >> antsCount;
    input >> Q;
}

std::vector<Ant*> AntAlgorithm::createAnts() {
    std::vector<Ant*> res;
    std::set<Node*> nodes = graph.getNodes();
    if (nodes.empty()) return res;
    
    std::set<int> nodeIds;
    for (Node* n: nodes) {
        nodeIds.insert(n->getId());
    }
    
    std::vector<int> nodeIdsVector(nodeIds.begin(), nodeIds.end());
    for (int i = 0; i < antsCount; i++) {
        int randomIndex = rand() % nodeIdsVector.size();
        int startNodeId = nodeIdsVector[randomIndex];
        Ant* ant = new Ant(startNodeId, nodeIds);
        res.push_back(ant);
    }
    return res;
}

void AntAlgorithm::deleteAnts(std::vector<Ant*> ants) {
    for (Ant* ant: ants) {
        delete ant;
    }
}

std::pair<std::vector<int>, double> AntAlgorithm::ShortestHamiltonLoop() {
    std::ofstream out("output2.txt");
    std::set<Node*> nodes = graph.getNodes();
    if (nodes.size() < 2) {
        return {std::vector<int>(), 0};
    }
    std::cout << "Starting Ant Algorithm with " << nodes.size() << " nodes" << std::endl;
    int maxId = 0;
    for (Node* node : nodes) {
        int id = node->getId();
        if (node->getId() > maxId) {
            maxId = id;
        }
    }
    PheromoneManager* phm = new PheromoneManager(evaporationRate, maxId + 1);
    std::vector<int> bestTour;
    double bestTourLength = INFINITY;
    int noImprovementCount = 0;
    const int MAX_NO_IMPROVEMENT = 400;
    bool hamiltonLoopExceptionThrown = false;
    std::string errMsg;
    
    for (int iteration = 0; iteration < 4000 && noImprovementCount < MAX_NO_IMPROVEMENT; iteration++) {
        bool improved = false;
        std::vector<Ant*> ants = createAnts();
        
        for (int i = 0; i < ants.size(); i++) {
    try {
        while (!ants[i]->getUnvisited().empty()) {
            std::vector<std::pair<int, double>> probs;
            try {
                probs = ants[i]->calcProbs(alpha, beta, phm, graph);
            } catch (const NotFindHamiltonLoopException& e) {
                break;
            }
            
            if (probs.empty()) {
                break;
            }
            
            int chosen = ants[i]->chooseNode(probs);
            if (chosen != -1) {
                ants[i]->move(chosen, graph);
            } else {
                break;
            }
        }
        if (ants[i]->getUnvisited().empty()) {
            double currentLength = ants[i]->getTourLength(graph);
            if (currentLength < INFINITY && currentLength < bestTourLength) {
                bestTourLength = currentLength;
                bestTour = ants[i]->getTour();
                improved = true;
            }
            if (currentLength != INFINITY) {
                double pheromones = phm->getFromTour(bestTour);
                out << i << " " << iteration << " " << currentLength << " " << bestTourLength << " " << pheromones << std::endl;
            }
        }
        
        } catch (const std::exception& e) {
                std::cout << "Ant " << i << " failed: " << e.what() << std::endl;
                continue; 
            }
        }

        phm->evaporate();
        phm->updateFromAnts(ants, graph, Q);
        if (!bestTour.empty() && bestTourLength < INFINITY) {
            double eliteDeposit = Q * 10.0 / bestTourLength;
            for (int i = 0; i < bestTour.size() - 1; i++) {
                phm->depPheromone(bestTour[i], bestTour[i + 1], eliteDeposit);
            }
            phm->depPheromone(bestTour.back(), bestTour.front(), eliteDeposit);
        }
        deleteAnts(ants);
        if (improved) {
            noImprovementCount = 0;
            improved = false;
            std::cout << "Iteration " << iteration << ": Improved tour length = " << bestTourLength << std::endl;
        } else {
            // std::cout << "Iteration " << iteration << " better way not found" << std::endl;
            noImprovementCount++;
        }
    }
    delete phm;
    out.close();
    return {bestTour, bestTourLength};
}