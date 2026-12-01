#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "dijkstra.h"
#include "minheap.h"

// distance from source to itself
#define SOURCE_DISTANCE 0

// Dijkstra from src on adjacency list, returns array of n distances
int *dijkstra_list(graph_list *g, int src) {
    if (!g) return NULL;
    int n = g->n;
    int *dist = malloc(n * sizeof(*dist));
    _Bool *used = calloc(n, sizeof(*used));  // false = not settled yet
    if (!dist || !used) {
        fprintf(stderr, "Allocation error\n");
        free(dist);
        free(used);
        return NULL;
    }

    for (int i = 0; i < n; i++)
        *(dist + i) = INF;
    *(dist + src) = SOURCE_DISTANCE;

    minheap *heap = minheap_create(n);
    if (!heap) {
        free(dist);
        free(used);
        return NULL;
    }
    if (!minheap_push(heap, SOURCE_DISTANCE, src)) {
        minheap_free(heap);
        free(dist);
        free(used);
        return NULL;
    }

    while (heap->size > 0) {
        int u, du;
        minheap_pop(heap, &du, &u);

        // old heap entry, skip it
        if (*(used + u) || du != *(dist + u)) continue;
        *(used + u) = true;

        // go through adjacency list of u
        for (edge *e = *(g->adj + u); e; e = e->next) {
            int v = e->to;
            if (*(used + v)) continue;
            if (du > INF - e->weight) continue;  // would overflow
            int nd = du + e->weight;
            if (nd < *(dist + v)) {
                *(dist + v) = nd;
                if (!minheap_push(heap, nd, v)) {
                    minheap_free(heap);
                    free(dist);
                    free(used);
                    return NULL;
                }
            }
        }
    }

    minheap_free(heap);
    free(used);
    return dist;
}

// Dijkstra from every vertex, returns n x n distance matrix
int *dijkstra_apsp(graph_list *g) {
    if (!g) return NULL;
    int n = g->n;
    int *all = malloc((size_t)n * n * sizeof(*all));
    if (!all) {
        fprintf(stderr, "Allocation error\n");
        return NULL;
    }

    for (int src = 0; src < n; src++) {
        int *dist = dijkstra_list(g, src);
        if (!dist) {
            free(all);
            return NULL;
        }
        for (int v = 0; v < n; v++)
            *(all + (size_t)src * n + v) = *(dist + v);
        free(dist);
    }
    return all;
}
