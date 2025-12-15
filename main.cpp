#include <iostream>
#include "Graph.h"
#include "Node.h"
#include "LIAN.h"
#include "AntAlg.h"
#include "algorithm.h"
using namespace std;

int main(int argc, char** argv)
{
    if(argc != 4)
    {
        cout<<"./a.out points.txt bin_file.txt configuration.txt";
        return -1;
    }
    const char* points = argv[1];
    const char* binMap = argv[2];
    const char* config = argv[3];
    int radius, angle;
    cout<<"Введите для радиус и угол в градусах: ";
    cin>>radius>>angle;
    try { 
        Liant liant;
        liant.readFile(points);
        auto w = liant.calculateWeights(radius, angle, binMap);
        liant.createGraph(w);
        liant.findFinalPath(config);
    } catch (const LIANAlgorithmException& lae) {
        cout << lae << endl;
    }
    return 0;
}