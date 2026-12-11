#include <stdio.h>
#include <stdlib.h>
#include "floyd.h"

// Floyd-Warshall on adjacency matrix, matrix becomes distance matrix
void floyd_warshall_matrix(graph_matrix *g) {
    if (!g) return;
    int n = g->n;

    // no edge between different vertices means infinity
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int *w = *(g->weight + i) + j;
            if (i != j && *w == NO_EDGE) *w = INF;
        }
    }

    for (int k = 0; k < n; k++) {
        int *dk = *(g->weight + k);
        for (int i = 0; i < n; i++) {
            int *di = *(g->weight + i);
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

// Floyd-Warshall from adjacency list, returns n x n distance matrix
int *floyd_warshall_list(graph_list *g) {
    if (!g) return NULL;
    int n = g->n;
    int *dist = malloc((size_t)n * n * sizeof(*dist));
    if (!dist) {
        fprintf(stderr, "Allocation error\n");
        return NULL;
    }

    // build the initial distance matrix from the list
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            *(dist + (size_t)i * n + j) = (i == j) ? 0 : INF;
        for (edge *e = *(g->adj + i); e; e = e->next)
            *(dist + (size_t)i * n + e->to) = e->weight;
    }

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
    return dist;
}
