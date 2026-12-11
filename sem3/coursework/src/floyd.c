#include <stdio.h>
#include <stdlib.h>
#include "floyd.h"

// Floyd-Warshall on n x n distance matrix, updates it in place
void floyd_warshall(int *dist, int n) {
    for (int k = 0; k < n; k++) {
        int *dk = dist + (size_t)k * n;
        for (int i = 0; i < n; i++) {
            int *di = dist + (size_t)i * n;
            int dik = *(di + k);
            if (dik == INF) continue;
            for (int j = 0; j < n; j++) {
                int dkj = *(dk + j);
                if (dkj == INF) continue;
                int nd = dik + dkj;
                if (nd < *(di + j)) *(di + j) = nd;
            }
        }
    }
}

// build n x n distance matrix from adjacency matrix
int *floyd_matrix_dist(graph_matrix *g) {
    if (!g) return NULL;
    int n = g->n;
    int *dist = malloc((size_t)n * n * sizeof(*dist));
    if (!dist) {
        fprintf(stderr, "Allocation error\n");
        return NULL;
    }

    // no edge between different vertices means infinity
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int w = *(*(g->weight + i) + j);
            int *d = dist + (size_t)i * n + j;
            if (i == j) *d = 0;
            else if (w == NO_EDGE) *d = INF;
            else *d = w;
        }
    }
    return dist;
}

// build n x n distance matrix from adjacency list
int *floyd_list_dist(graph_list *g) {
    if (!g) return NULL;
    int n = g->n;
    int *dist = malloc((size_t)n * n * sizeof(*dist));
    if (!dist) {
        fprintf(stderr, "Allocation error\n");
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            *(dist + (size_t)i * n + j) = (i == j) ? 0 : INF;
        for (edge *e = *(g->adj + i); e; e = e->next)
            *(dist + (size_t)i * n + e->to) = e->weight;
    }
    return dist;
}
