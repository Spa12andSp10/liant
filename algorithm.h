#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "LIAN.h"
#include "AntAlg.h"
#include <vector>
#include <string>

class Error{

};

class Liant{
    Graph* graph;
    std::vector<std::string> allNames;
    std::vector<Point*> allCoords;
public:
    Liant() : graph(nullptr) {}
    void readFile(const char* pointsFile);
    std::map<std::pair<Point*, Point*>, double> calculateWeights(int radius, double angle, const char* mapFile);
    void createGraph(const std::map<std::pair<Point*, Point*>, double>& weights);
    std::vector<int> findFinalPath(std::string cfgFileName);
    void drawBest(std::vector<int> best, int radius, double angle, const char* mapFile);
};

#endif