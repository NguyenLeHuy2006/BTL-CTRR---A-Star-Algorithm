#ifndef ALGO_H
#define ALGO_H

#include "PathNode.h"
#include <string>

PathNode *dijkstraShortestPath(double adjMatrix[100][100], int n, int start, int goal);

#endif
