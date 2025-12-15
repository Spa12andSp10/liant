#include "LIAN.h"


Map::Map(const char* filename, int len, int wid) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw LIANAlgorithmException("MapException", "Cannot open file" + std::string(filename));
    }
    if (len < 0 || wid < 0) {
        throw LIANAlgorithmException("MapException", "Length and width must be positive numbers");
    }
    length = len;
    width = wid;

    data = new char*[width];
    for (int i = 0; i < width; i++) {
        data[i] = new char[length];
    }
    
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < length; j++) {
            in >> data[i][j];
        }
    }
}

Map::Map(const char* filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw LIANAlgorithmException("MapException", "Cannot open file" + std::string(filename));
    }
    in >> length;
    in >> width;
    if (length < 0 || width < 0) {
        throw LIANAlgorithmException("MapException", "Length and width must be positive numbers");
    }
    data = new char*[width];
    for (int i = 0; i < width; i++) {
        data[i] = new char[length];
    }
    
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < length; j++) {
            in >> data[i][j];
        }
    }
}

Map::~Map() {
    for (int i = 0; i < width; i++) {
        delete[] data[i];
    }
    delete[] data;
}

int Map::getWidth() const {
    return width;
}

int Map::getLength() const {
    return length;
}

char Map::getElByPos(int x, int y) const {
    if (x < 0 || x >= length || y < 0 || y >= width) {
        throw LIANAlgorithmException("MapException", "Cannot get map element at (" + std::to_string(x) + ", " + std::to_string(y) + ")");
    }
    return data[y][x];
}

void Map::setElByPos(int x, int y, char chr) {
    if (x < 0 || x >= length || y < 0 || y >= width) {
        throw LIANAlgorithmException("MapException", "Cannot set map element at (" + std::to_string(x) + ", " + std::to_string(y) + ")");
    }
    data[y][x] = chr;
}

void Map::clearTrash() {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < length; j++) {
            if (data[i][j] == '2' || data[i][j] == '.') {
                data[i][j] = '0';
            }
        }
    }
}

MapPiece::MapPiece(Map* map, int x0, int y0, int x1, int y1) {
    p_length = x1 - x0;
    p_width = y1 - y0;
    p_data = new char*[p_width];
    for (int i = 0; i < p_width; i++) {
        p_data[i] = new char[p_length];
    }
    for (int y = y0; y < y1; y++) {
        for (int x = x0; x < x1; x++) {
            p_data[y - y0][x - x0] = map->getElByPos(x, y);
        }
    }
}

int MapPiece::getWidth() const {
    return p_width;
}

int MapPiece::getLength() const {
    return p_length;
}

char MapPiece::getElByPos(int x, int y) const {
    return p_data[y][x];
}

MapPiece::~MapPiece() {
    for (int i = 0; i < p_width; i++) {
        delete[] p_data[i];
    }
    delete[] p_data;
}

std::ostream& operator<<(std::ostream& os, const MapPiece& mp) {
    for (int i = 0; i < mp.getWidth(); i++) {
        for (int j = 0; j < mp.getLength(); j++) {
            os << mp.getElByPos(j, i);
        }
        os << std::endl;
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, const Map& obj) {
    for (int i = 0; i < obj.getWidth(); i++) {
        for (int j = 0; j < obj.getLength(); j++) {
            os << obj.getElByPos(j, i);
        }
        os << std::endl;
    }
    return os;
}

Point::Point(int xCoord, int yCoord, double euc, Point* pt) {
    x = xCoord;
    y = yCoord;
    euclid = euc;
    previous = pt;
    pWay = 0;
}

Point* Point::makeCopyPtr() {
    int x_cpy = this->x;
    int y_cpy = this->y;
    int euclid_cpy = this->euclid;
    int pWay_cpy = this->pWay;
    Point* pt_cpy = new Point(x_cpy, y_cpy, euclid_cpy, this->previous);
    pt_cpy->pWay += pWay_cpy;
    return pt_cpy;
}

double Point::distance(Point* other) const {
    if (cached_other == other && cached_distance >= 0) {
        return cached_distance;
    }
    int xx = other->x - this->x;
    int yy = other->y - this->y;
    cached_distance = sqrt(xx * xx + yy * yy);
    cached_other = other;
    return cached_distance;
}

double Point::angle(Point* next, bool inDegrees) const {
    if (cached_angle_other == next && cached_angle >= 0) {
            return cached_angle;
    }
    Point* prev = this->previous;

    if (prev == nullptr) {return 1.0;}

    double mod1 = distance(prev);
    if (!mod1) { return 1.0; }
    double mod2 = distance(next);

    int xCoord1 = this->x - prev->x;
    int xCoord2 = next->x - this->x;
    int yCoord1 = this->y - prev->y;
    int yCoord2 = next->y - this->y;

    double cosa = (xCoord1 * xCoord2 + yCoord1 * yCoord2) / (mod1 * mod2);

    double ang = acos(cosa);

    if (inDegrees) {
        ang *= 180 / M_PI;
    }
    cached_angle = ang;
    cached_angle_other = next;
    return cached_angle;
}

bool Point::isAllowedByAngle(Point* next, double angle, bool inDegrees) const {
    double ang = this->angle(next, inDegrees);
    if (angle >= ang) {
        return true;
    } else {
        return false;
    }
}

bool Point::isNotObstacle(Point* next, Map* map) const {
    if (map->getElByPos(next->x, next->y) == '1') {
        return false;
    }
    else {
        return true;
    }
}

std::vector<std::pair<int, int>> Point::pointsBetween(Point* next) const{
    std::vector<std::pair<int, int>> res;
    int x0 = this->x;
    int y0 = this->y;
    int x1 = next->x;
    int y1 = next->y;
    
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;
    
    while (true) {
        if ((x0 != this->x || y0 != this->y) && (x0 != next->x || y0 != next->y)) {
           res.push_back({x0, y0});
        }
        
        if (x0 == x1 && y0 == y1) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
    return res;
}

bool Point::isSectionAllowed(Point* next, Map* map) const {
    
    if (!isNotObstacle(next, map)) { return false; }
    std::vector<std::pair<int, int>> pointsBetween = this->pointsBetween(next);
    for (const std::pair<int, int>& coords : pointsBetween) {
        if (map->getElByPos(coords.first, coords.second) == '1') {
            return false;
        }
    }
    return true;
}

std::vector<Point*> Point::reachablePoints(int radius, int borderX, int borderY, Point* end) {
    std::vector<Point*> res;

    int xc = this->x;
    int yc = this->y;
    int m = borderX;
    int n = borderY;
    
    int x = 0; 
    int y = radius;
    int d = 3 - 2 * radius;

    while (x <= y) {
        int points[8][2] = {
            {xc + x, yc + y}, {xc - x, yc + y},
            {xc + x, yc - y}, {xc - x, yc - y},
            {xc + y, yc + x}, {xc - y, yc + x},
            {xc + y, yc - x}, {xc - y, yc - x}
        };

        for (int i = 0; i < 8; i++) {
            int px = points[i][0];
            int py = points[i][1];
            
            if (px >= 0 && px < m && py >= 0 && py < n) {
                Point* pt = new Point(px, py, 0.0, this);
                res.push_back(pt);
            }
        }
        x++;
        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            y--;
            d = d + 4 * (x - y) + 10;
        }
    }

    return res;
}

bool PointComparator::operator()(Point* a, Point* b) const {
        return (a->pWay + a->euclid) > (b->pWay + b->euclid);
    }

LIAN::LIAN(double maxAngle, int radius, Map* map, Point* start, Point* end, std::vector<Point*> ac, bool inDegrees) {
    this->maxAngle = maxAngle;
    this->radius = radius;
    this->start = start;
    this->end = end;
    this->map = map;
    this->isAngleInDegrees = inDegrees;
    this->bestWayLen = 0.0;
    this->allCoords = ac;

}

LIAN::LIAN(const char* configurationFileName, Map* map) {
    std::ifstream in(configurationFileName);
    double ma;
    int r;
    int startX, startY;
    int endX, endY;
    bool inDegs;
    in >> ma;
    in >> r;
    in >> startX >> startY;
    in >> endX >> endY;
    in >> inDegs;
    in.close();
    this->maxAngle = ma;
    this->radius = r;
    this->start = new Point(startX, startY);
    this->end = new Point(endX, endY);
    this->map = map;
    if (map->getElByPos(startX, startY) == '1') { 
        std::cout << "Invalid start!" << std::endl;
    }
    if (map->getElByPos(endX, endY) == '1') {
        std::cout << "Invalid end!" << std::endl;
    }
    this->isAngleInDegrees = inDegs;
    this->bestWayLen = 0.0;
}

LIAN::~LIAN() {
    std::set<Point*> allPoints;
    
    while (!open.empty()) {
        allPoints.insert(open.top());
        open.pop();
    }

    for (Point* pt : closed) {
        allPoints.insert(pt);
    }
    
    for (Point* pt : bestWay) {
        allPoints.insert(pt);
    }
    
    for (Point* pt : allPoints) {
        bool isExternalPoint = false;
        
        for (Point* externalPt : allCoords) {
            if (pt == externalPt) {
                isExternalPoint = true;
                break;
            }
        }
        if (pt == start || pt == end) {
            isExternalPoint = true;
        }
        
        if (!isExternalPoint) {
            delete pt;
        }
    }
}

std::priority_queue<Point*, std::vector<Point*>, PointComparator> LIAN::getOpen() const {
    return open;
}

Map* LIAN::getMap() {
    return map;
}

void LIAN::addPointsToOpenIfPossible(Point* point) {

    map->setElByPos(point->x, point->y, '.');

    std::vector<Point*> reachablePts = point->reachablePoints(radius, map->getLength(), map->getWidth(), end);

    for (Point* pt : reachablePts) {

        char mapChar = map->getElByPos(pt->x, pt->y);

        if (mapChar == '2' || mapChar == '.') {
            delete pt;
            continue;
        }

        if (point->isAllowedByAngle(pt, maxAngle, isAngleInDegrees) && point->isSectionAllowed(pt, map)) {
            for (Point* coord : allCoords) {
                if (coord != point && coord != pt) {
                    double distToCoord = pt->distance(coord);
                    if (distToCoord <= radius) {
                        if (pt->isSectionAllowed(coord, map)) {
                            double totalWay = point->pWay + point->distance(pt) + distToCoord;
                            if (weights.find(coord) != weights.end()) {
                            if (totalWay < weights[coord]) {
                            weights[coord] = totalWay;
                            coordPredecessors[coord] = pt;
                        }
                        } else {
                        weights[coord] = totalWay;
                        coordPredecessors[coord] = pt;
                        }
                        }
                    }
                }
            }
            
            pt->euclid = pt->distance(end);
            if (pt->previous != nullptr) {
                pt->pWay = point->pWay + pt->distance(point);
            }
            open.push(pt);
            map->setElByPos(pt->x, pt->y, '2');
        }
        else {
            delete pt; 
        }
    }
}

bool LIAN::isEndPointReachable(Point* pt) {
    if (pt->isSectionAllowed(end, map) && pt->isAllowedByAngle(end, maxAngle)) {
        return true;
    }
    else {
        return false;
    }
}

void LIAN::setBestWayByPoint(Point* pt) {
    bestWayLen = pt->pWay;
    Point* current = pt;
    while (current != nullptr) {
        bestWay.push_back(current);
        current = current->previous;
    }
}

bool LIAN::findOptimalWay() {
    std::cout << "Map size: " << map->getLength() << " x " << map->getWidth() << std::endl;
    std::cout << "Start: (" << start->x << ", " << start->y << ")" << std::endl;
    std::cout << "End: (" << end->x << ", " << end->y << ")" << std::endl;

    start->euclid = start->distance(end);
    open.push(start);
    
    while (!open.empty()) {
        Point* a = open.top();
        open.pop();

        if (abs(a->x - end->x) < radius && abs(a->y - end->y) < radius) {
            if (a->isSectionAllowed(end, map)) {
                Point* curr = new Point(end->x, end->y, 0.0, a);
                curr->pWay = a->pWay + a->distance(end);
                setBestWayByPoint(curr);
                return true;
            }
        }
        
        if (a->x == end->x && a->y == end->y) {
            setBestWayByPoint(a);
            return true;
        }
        
        closed.push_back(a);
        map->setElByPos(a->x, a->y, '.');
        addPointsToOpenIfPossible(a);
    }
    map->setElByPos(start->x, start->y, 'A');
    map->setElByPos(end->x, end->y, 'B');
    return false;
}

void LIAN::drawLineBetween(Point* first, Point* second, bool SavingResults) {
    std::vector<std::pair<int, int>> between = first->pointsBetween(second);
    for (const std::pair<int, int>& coords : between) {
        map->setElByPos(coords.first, coords.second, '*');
    }
    map->setElByPos(first->x, first->y, '*');
    map->setElByPos(second->x, second->y, '*');
}

void LIAN::drawBestWay(bool pointsBetween, bool clearTrash) {
    if (clearTrash) {
        map->clearTrash();
    }
    if (!pointsBetween) {
        for (Point* pt : bestWay) {
            map->setElByPos(pt->x, pt->y, '*');
        }
    }
    else {
        for (int i = 0; i < bestWay.size() - 1; i++) {
            drawLineBetween(bestWay[i + 1], bestWay[i]);
        }
    }
    map->setElByPos(start->x, start->y, 'A');
    map->setElByPos(end->x, end->y, 'B');
}

void LIAN::saveBestWay(std::string filename, std::string directory, bool pointsBetween, bool includeOpenAndClosed) {
    fs::path dir_path = directory;
    std::ofstream out(dir_path / filename);
    if (!pointsBetween) {
        for (int i = bestWay.size() - 1; i >= 0; i--) {
            out << bestWay[i] << std::endl;
        }
    }
    else {
        std::set<std::pair<int, int>> allPoints;
        for (int i = bestWay.size() - 1; i >= 0; i--) {
            allPoints.insert({bestWay[i]->x, bestWay[i]->y});
            if (i > 0) {
                std::vector<std::pair<int, int>> between = bestWay[i]->pointsBetween(bestWay[i-1]);
                allPoints.insert(between.begin(), between.end());
            }
        }
        bool first = true;
        for (const auto& point : allPoints) {
            if (!first) out << std::endl;
            out << point.first << " " << point.second;
            first = false;
        }
    }
    out.close();
}

void LIAN::saveMap(const char* filename, std::string directory) {
    fs::path dir = directory;
    std::ofstream out(dir / filename);
    out << *map;
    out.close();
}


std::ostream& operator<<(std::ostream& os, const std::priority_queue<Point*, std::vector<Point*>, PointComparator>& pq) {
    std::priority_queue<Point*, std::vector<Point*>, PointComparator> open = pq;
    while (!open.empty()) {
    Point* curr = open.top();
    double e = curr->euclid;
    double p = curr->pWay;
    double priority = e + p;
    os << "Point (" << curr->x << ", " << curr->y << "), Euclid: " << e 
                      << ", Passed way: " << p << ", Priority: " << priority << std::endl;
    open.pop();
  }
  return os;
}

std::ofstream& operator<<(std::ofstream& ofs, Point* point) {
    ofs << point->x << " " << point->y << std::endl;
    return ofs;
}

LIANAlgorithmException::LIANAlgorithmException(std::string nm, std::string msg) {
    this->name = nm;
    this->message = msg;
}

std::ostream& operator<<(std::ostream& os, const LIANAlgorithmException& lae) {
    os << lae.getName() << " " << lae.getMessage() << std::endl;
    return os;
}