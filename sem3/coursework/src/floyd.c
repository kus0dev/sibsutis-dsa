#include "floyd.h"

// Floyd-Warshall on adjacency matrix, matrix becomes distance matrix
void floyd_warshall(graph_matrix *g) {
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
