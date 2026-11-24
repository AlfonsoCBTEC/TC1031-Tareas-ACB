/*
 * graph.h
 *
 *  Created on: 13/11/2026
 *      Author: Alfonso Carranza Bassoco
 */

#ifndef Graph_H_
#define Graph_H_

#include <string>
#include <stdio.h>
#include <sstream>
#include <fstream>
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <list>
#include <algorithm>

using namespace std;

class Graph {
private:
    int edgesList;
    int edgesMat;
    int nodes;
    vector<int> *adjList;
    int *adjMatrix;


public:
    Graph(int);
    Graph();
};


#endif /* Graph_H_ */
    
