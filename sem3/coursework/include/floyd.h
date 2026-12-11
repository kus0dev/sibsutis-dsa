#ifndef FLOYD_H
#define FLOYD_H

#include <limits.h>
#include "graph.h"

// distance to an unreachable vertex
#define INF INT_MAX

// Floyd-Warshall on n x n distance matrix, updates it in place
void floyd_warshall(int *dist, int n);

// build n x n distance matrix from adjacency matrix
int *floyd_matrix_dist(graph_matrix *g);

// build n x n distance matrix from adjacency list
int *floyd_list_dist(graph_list *g);

#endif
