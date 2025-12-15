#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "LIAN.h"
#include "AntAlg.h"
#include <vector>
#include <string>

class Error{

};

class PathCache {
private:
    std::map<std::pair<Point*, Point*>, double> cache;
public:
    void addPath(Point* a, Point* b, double distance) {
        cache[{a, b}] = distance;
        cache[{b, a}] = distance;
    }
    bool getPath(Point* a, Point* b, double& distance) {
        auto it = cache.find({a, b});
        if (it != cache.end()) {
            distance = it->second;
            return true;
        }
        return false;
    }
    void saveCachedPath(Point* endpt, Point* prev, std::string filename, std::string directory) {
    if (endpt != nullptr) {
        fs::path dir_path = directory;
        std::ofstream out(dir_path / filename);
        
        // Собираем все точки от конца к началу
        std::vector<Point*> path;
        Point* current = prev;
        
        while (current != nullptr) {
            path.push_back(current);
            current = current->previous;
        }
        
        // Выводим в обратном порядке (от начала к концу)
        for (int i = path.size() - 1; i >= 0; i--) {
            out << path[i]->x << " " << path[i]->y << std::endl;
        }
        
        out.close();
    }
}
    bool contains(Point* a, Point* b) {
        return cache.find({a, b}) != cache.end();
    }
};

class Liant{
    Graph* graph;
    std::vector<std::string> allNames;
    std::vector<Point*> allCoords;
    PathCache pathCache;
public:
    Liant() : graph(nullptr) {}
    void readFile(const char* pointsFile);
    std::map<std::pair<Point*, Point*>, double> calculateWeights(int radius, double angle, const char* mapFile);
    void createGraph(const std::map<std::pair<Point*, Point*>, double>& weights);
    void findFinalPath(std::string cfgFileName);
};

#endif