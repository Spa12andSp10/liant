#include <iostream>
#include "Graph.h"
#include "Node.h"
#include "LIAN.h"
#include "AntAlg.h"
#include "algorithm.h"
using namespace std;

int main()
{
    int radius, angle;
    cout<<"Введите для радиус и угол в градусах: ";
    cin>>radius>>angle;
    try {
        Liant liant;
        liant.readFile("points.txt");
        auto w = liant.calculateWeights(radius, angle, "bin_file.txt");
        liant.createGraph(w);
        auto w2 = liant.findFinalPath("configuration.txt");
        liant.drawBest(w2, radius, angle, "bin_file.txt");
    } catch (const LIANAlgorithmException& lae) {
        cout << lae << endl;
    }
    return 0;
}