#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <limits.h>
#include "graph.h"

// distance to an unreachable vertex
#define INF INT_MAX

// Dijkstra from src on adjacency matrix, returns array of n distances
int *dijkstra_matrix(graph_matrix *g, int src);

// Dijkstra from src on adjacency list, returns array of n distances
int *dijkstra_list(graph_list *g, int src);

// Dijkstra from every vertex on adjacency matrix, returns n x n distances
int *dijkstra_apsp_matrix(graph_matrix *g);

// Dijkstra from every vertex on adjacency list, returns n x n distances
int *dijkstra_apsp_list(graph_list *g);

#endif
