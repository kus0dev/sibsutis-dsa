#ifndef FLOYD_H
#define FLOYD_H

#include <limits.h>
#include "graph.h"

// distance to an unreachable vertex
#define INF INT_MAX

// Floyd-Warshall on adjacency matrix, matrix becomes distance matrix
void floyd_warshall_matrix(graph_matrix *g);

// Floyd-Warshall from adjacency list, returns n x n distance matrix
int *floyd_warshall_list(graph_list *g);

#endif
