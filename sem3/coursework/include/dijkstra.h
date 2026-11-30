#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <limits.h>
#include "graph.h"

// distance to an unreachable vertex
#define INF INT_MAX

// Dijkstra from src on adjacency list, returns array of n distances
int *dijkstra_list(graph_list *g, int src);

// Dijkstra from every vertex, returns n x n distance matrix
int *dijkstra_apsp(graph_list *g);

#endif
