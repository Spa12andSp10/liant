#include "algorithm.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <map>
#include <utility>
#include <filesystem>

namespace fs = std::filesystem;


void Liant::readFile(const char* pointsFile)
{
    std::ifstream file(pointsFile);
    std::string line;
    if(!file.is_open())
    {
        return;
    }
    std::getline(file, line);
    while(std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string number, name;
        int x, y;
        iss >> number >> name >> x >> y;
        allNames.push_back(number);
        Point* p = new Point(x, y);
        allCoords.push_back(p);
    }
}

std::map<std::pair<Point*, Point*>, double> Liant::calculateWeights(int radius, double angle, const char* mapFile)
{
    std::string Edge_path = "edge";
    std::string Maps = "maps";
    fs::create_directory(Edge_path);
    fs::create_directory(Maps);
    std::map<std::pair<Point*, Point*>, double> weights;
    std::vector<std::pair<Point*, Point*>> allPairs;
    std::vector<std::pair<std::string, std::string>> forFiles;

    for (int i = 0; i < allCoords.size(); i++) {
        for (int j = i + 1; j < allCoords.size(); j++) {
            allPairs.push_back(std::make_pair(allCoords[i], allCoords[j]));
            forFiles.push_back(std::make_pair(std::to_string(i), std::to_string(j)));
        }
    }

    for(int i = 0; i < allPairs.size(); i++)
    {
        Point* start = allPairs[i].first;
        Point* end = allPairs[i].second;
        std::string startToFile = forFiles[i].first;
        std::string endToFile = forFiles[i].second;

        std::string edgeFN = "Edge" + startToFile + "-" + endToFile + ".txt";
        std::string mapFN = "Map" + startToFile + "-" + endToFile + ".txt";
        Map* map = new Map(mapFile);
        LIAN lian(angle, radius, map, start, end, allCoords, ANGLE_IN_DEGREES);
        ;

        double cachedDistance;
        if (pathCache.getPath(start, end, cachedDistance)) {
            std::cout << "Using cached distance from (" << start->x << "," << start->y 
                      << ") to (" << end->x << "," << end->y << "): " << cachedDistance << std::endl;
            weights[allPairs[i]] = cachedDistance;
            
            // lian.saveBestWay(edgeFN, Edge_path);
            pathCache.saveCachedPath(end, lian.getPrevFor(end), edgeFN, Edge_path);
            // lian.saveMap(mapFN.c_str(), Maps);
            continue;
        }
        
        try {
            if(lian.findOptimalWay()) 
            {
                double pathLength = lian.getBest();
                std::cout << "Path from (" << start->x << "," << start->y 
                          << ") to (" << end->x << "," << end->y 
                          << "): " << pathLength << std::endl;
                
                pathCache.addPath(start, end, pathLength);
                weights[allPairs[i]] = pathLength;
                lian.saveBestWay(edgeFN, Edge_path);

                std::map<Point*, double, PointPtrComparator> ways = lian.getWeights();
                if (!ways.empty()) {
                    std::cout << "Found " << ways.size() << " reachable points from this path:" << std::endl;
                    for (const auto& [point, distance] : ways) {
                        std::cout << "  Point (" << point->x << "," << point->y 
                                  << ") is reachable with distance: " << distance << std::endl;
                        
                        pathCache.addPath(start, point, distance);
                    }
                }
            }
            else 
            {
                std::cerr << "No path found from (" << start->x << "," << start->y 
                          << ") to (" << end->x << "," << end->y << ")" << std::endl;
                weights[allPairs[i]] = INFINITY;
                pathCache.addPath(start, end, INFINITY);
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Error processing path from (" << start->x << "," << start->y 
                      << ") to (" << end->x << "," << end->y 
                      << "): " << e.what() << std::endl;
            weights[allPairs[i]] = INFINITY;
            pathCache.addPath(start, end, INFINITY);
        }
        lian.saveMap(mapFN.c_str(), Maps);
        delete map;
    }
    return weights;
}

void Liant::createGraph(const std::map<std::pair<Point*, Point*>, double>& weights)
{
    if (!graph) 
    {
        graph = new Graph();
    }

    for(int i = 0; i < allNames.size(); i++)
    {
        for(int j = i + 1; j < allNames.size(); j++)
        {
            auto key = std::make_pair(allCoords[i], allCoords[j]);
            auto it = weights.find(key);
            if(it != weights.end() && it->second > 0)
            {
                double weight = it->second;
                graph->addEdge(allNames[i], allNames[j], weight, NOT_ORIENTED_EDGE);
            }
        }
    }
}

void Liant::findFinalPath(std::string cfgFileName)
{ 
    fs::path directory = "edge";
    std::ofstream file(directory / "best_tour.txt");
    AntAlgorithm antAlg(*graph, cfgFileName);
    auto result = antAlg.ShortestHamiltonLoop();
    
    std::cout << "Best tour length: " << result.second << std::endl;
    std::cout << "Best tour: ";
    for (int nodeId : result.first) {
        std::cout << nodeId << " ";
        file << nodeId << " ";
    }
    std::cout << result.first[0];
    file << result.first[0];
    std::cout << std::endl;
}
