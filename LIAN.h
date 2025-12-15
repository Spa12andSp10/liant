#ifndef _LIAN_H
#define _LIAN_H

#include <vector>
#include <set>
#include <cmath>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_set>
#include <map>
#include <filesystem>

const bool ANGLE_IN_DEGREES = true;
const bool INCLUDE_POINTS_BETWEEN = true;
const bool NOT_CLEAR_TRASH = false;
const bool INCLUDE_OPEN_AND_CLOSED = true;

namespace fs = std::filesystem;

class LIANAlgorithmException {
    std::string name;
    std::string message;
public:
    LIANAlgorithmException(std::string nm, std::string msg);
    std::string getMessage() const {return message;}
    std::string getName() const {return name;}
};

std::ostream& operator<<(std::ostream& os, const LIANAlgorithmException& e);

class Map {
    char** data;
    int length;
    int width;
public:
    Map(const char* filename, int len, int wid);
    Map(const char* filename);
    ~Map();
    int getLength() const;
    int getWidth() const;
    char getElByPos(int x, int y) const;
    void setElByPos(int x, int y, char chr);
    void clearTrash();
};

class MapPiece {
    char** p_data; 
    int p_length;
    int p_width;
public:
    MapPiece(Map* map, int x0, int y0, int x1, int y1);
    ~MapPiece();
    int getLength() const;
    int getWidth() const;
    char getElByPos(int x, int y) const;
};


std::ostream& operator<<(std::ostream& os, const MapPiece& mp);

struct Point {

    int x;
    int y;
    double pWay;
    double euclid;
    Point* previous;

    mutable double cached_distance = -1.0;
    mutable Point* cached_other = nullptr;
    mutable double cached_angle = -1.0;
    mutable Point* cached_angle_other = nullptr;

    Point(int xCoord, int yCoord, double euc = 0.0, Point* pt = nullptr);
    Point* makeCopyPtr();
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
    bool operator==(const Point& other) {
        return (x == other.x && y == other.y);
    }
    bool operator!=(const Point& other) {
        return !(*this == other);
    }
    double distance(Point* other) const;
    double angle(Point* next, bool inDegrees = false) const;
    std::vector<std::pair<int, int>> pointsBetween(Point* next) const;
    bool isAllowedByAngle(Point* next, double angle, bool inDegrees = false) const;
    bool isNotObstacle(Point* next, Map* map) const;
    bool isSectionAllowed(Point* next, Map* map) const;
    std::vector<Point*> reachablePoints(int radius, int borderX, int borderY, Point* end);
};

std::ofstream& operator<<(std::ofstream& ofs, Point* point);

struct PointComparator {
    bool operator()(Point* a, Point* b) const;
};

struct PointPtrComparator {
    bool operator()(Point* a, Point* b) const {
        if (!a || !b) return false;
        if (a->x != b->x) return a->x < b->x;
        return a->y < b->y;
    }
};

std::ostream& operator<<(std::ostream& os, const Map& obj);

class LIAN {

    std::priority_queue<Point*, std::vector<Point*>, PointComparator> open;
    std::vector<Point*> closed;
    double maxAngle;
    bool isAngleInDegrees;
    int radius;
    Map* map;
    Point* start;
    Point* end;
    std::vector<Point*> allCoords;
    std::map<Point*, double, PointPtrComparator> weights;
    std::map<Point*, Point*, PointPtrComparator> coordPredecessors;
    std::vector<Point*> bestWay;
    double bestWayLen;
    bool isEndPointReachable(Point* pt);
    void setBestWayByPoint(Point* pt);
public:
    LIAN(double maxAngle, int radius, Map* map, Point* start, Point* end, std::vector<Point*> ac, bool inDegrees);
    LIAN(const char* configurationFileName, Map* map);
    ~LIAN();
    void addPointsToOpenIfPossible(Point* point);
    bool findOptimalWay();
    std::priority_queue<Point*, std::vector<Point*>, PointComparator> getOpen() const;
    Map* getMap();
    Point* getStart() {return start;}
    Point* getEnd() {return end;}
    double getBest() {return bestWayLen;}
    std::map<Point*, Point*, PointPtrComparator> getCP() const { return coordPredecessors; }
    Point* getPrevFor(Point* coord) const { 
    if (!coord) return nullptr;
    
    for (const auto& [key, value] : coordPredecessors) {
        if (key && key->x == coord->x && key->y == coord->y) {
            return value;
            }
        }
        return nullptr;
    }
    std::map<Point*, double, PointPtrComparator> getWeights() {return weights;}
    void setStart(Point* newStart) {start = newStart;}
    void setEnd(Point* newEnd) {end = newEnd;}
    void drawLineBetween(Point* first, Point* second, bool SavingResults = false);
    void drawBestWay(bool pointsBetween = false, bool clearTrash = true);
    void saveBestWay(std::string filename, std::string directory, bool pointsBetween = false, bool includeOpenAndClosed = false);
    void saveMap(const char* filename, std::string directory);
    const std::map<Point*, double, PointPtrComparator>& getPrecomputedWeights() const { return weights; }
    bool tryUsePrecomputedPath(Point* target, double& distance) const {
        auto it = weights.find(target);
        if (it != weights.end()) {
            distance = it->second;
            return true;
        }
        return false;
    }
}; 

std::ostream& operator<<(std::ostream& os, const std::priority_queue<Point*, std::vector<Point*>, PointComparator>& pq);

#endif