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
    while(std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string name;
        int x, y;
        iss >> name >> x >> y;
        allNames.push_back(name);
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

    int edgeNum = 1;
    for(int i = 0; i < allCoords.size(); i++)
    {
        for(int j = i + 1; j < allCoords.size(); j++)
        {
            Map* map = new Map(mapFile);
            std::string edgeFN = "Edge" + std::to_string(edgeNum) + ".txt";
            std::string mapFN = "Map" + std::to_string(edgeNum) + ".txt";
            LIAN lian(angle, radius, map, allCoords[i], allCoords[j], ANGLE_IN_DEGREES);
            edgeNum++;
            
            try {
                if(lian.findOptimalWay()) 
                {
                    
                    double pathLength = lian.getBest();
                    std::cout << "Path from " << i << " to " << j << ": " << pathLength << std::endl;
                    weights[std::make_pair(allCoords[i], allCoords[j])] = pathLength;
                    lian.saveBestWay(edgeFN, Edge_path);

                }
                else 
                {
                    std::cerr << "No path found from " << i << " to " << j << std::endl;
                    weights[std::make_pair(allCoords[i], allCoords[j])] = -1.0;
                }
            }
            catch (const std::exception& e) {
                std::cerr << "Error processing path from " << i << " to " << j << ": " << e.what() << std::endl;
                weights[std::make_pair(allCoords[i], allCoords[j])] = -1.0;
            }
            lian.saveMap(mapFN.c_str(), Maps);
            delete map;
        }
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

std::vector<int> Liant::findFinalPath(std::string cfgFileName)
{ 
    std::vector<int> best;
    AntAlgorithm antAlg(*graph, cfgFileName);
    auto result = antAlg.ShortestHamiltonLoop();
    
    std::cout << "Best tour length: " << result.second << std::endl;
    std::cout << "Best tour: ";
    for (int nodeId : result.first) {
        std::cout << nodeId << " ";
        best.push_back(nodeId);
    }
    std::cout << result.first[0];
    best.push_back(result.first[0]);
    std::cout << std::endl;
    return best;
}

void Liant::drawBest(std::vector<int> best, int radius, double angle, const char* mapFile)
{
    std::string Edge_path = "best_edge";
    fs::create_directory(Edge_path);
    int edgeNum = 1;
    for(int i = 0; i < best.size() - 1; i++)
    {
        Map* map = new Map(mapFile);
        std::string edgeFN = "BestEdge" + std::to_string(edgeNum++) + ".txt";
        LIAN lian(angle, radius, map, allCoords[best[i]], allCoords[best[i+1]]);
        lian.findOptimalWay();
        lian.saveBestWay(edgeFN, Edge_path);
    }
}