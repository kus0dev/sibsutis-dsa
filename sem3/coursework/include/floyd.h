#ifndef FLOYD_H
#define FLOYD_H

#include <limits.h>
#include "graph.h"

// distance to an unreachable vertex
#define INF INT_MAX

// Floyd-Warshall on adjacency matrix, matrix becomes distance matrix
void floyd_warshall(graph_matrix *g);

#endif
