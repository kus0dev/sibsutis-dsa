#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <utils.h>
#include "graph.h"
#include "dijkstra.h"
#include "floyd.h"

// graph sizes for the experiment
static const int SIZES[] = {100, 200, 400, 800};
#define SIZE_COUNT ((int)(sizeof(SIZES) / sizeof(SIZES[0])))

#define WEIGHT_MIN 1        // minimum edge weight
#define WEIGHT_MAX 100      // maximum edge weight
#define AVG_DEGREE 4        // average degree of a sparse graph
#define DIRECTED_PER_EDGE 2 // one undirected edge is two directed list nodes
#define RAND_SEED 12345
#define ITERS 5             // runs for time averaging

// stop the program if memory allocation failed
static void *check_alloc(void *ptr) {
    if (!ptr) {
        fprintf(stderr, "Allocation error\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

// getrand_int upper bound is exclusive, so add 1 to include maxw
static int random_weight(void) {
    return getrand_int(WEIGHT_MIN, WEIGHT_MAX + 1);
}

// sparse connected graph: random tree plus extra edges up to AVG_DEGREE
static graph_matrix *make_sparse_matrix(int n) {
    graph_matrix *g = graph_matrix_create(n);
    if (!g) return NULL;
    int target = n * AVG_DEGREE / 2;  // number of undirected edges

    // random tree keeps the graph connected
    for (int v = 1; v < n; v++)
        graph_matrix_add_edge(g, getrand_int(0, v), v, random_weight());

    // add random edges until the target density is reached
    int edges = n - 1;
    while (edges < target) {
        int u = getrand_int(0, n);
        int v = getrand_int(0, n);
        if (u == v || *(*(g->weight + u) + v) != NO_EDGE) continue;
        graph_matrix_add_edge(g, u, v, random_weight());
        edges++;
    }
    return g;
}

// complete graph, weights in [WEIGHT_MIN; WEIGHT_MAX]
static graph_matrix *make_complete_matrix(int n) {
    graph_matrix *g = graph_matrix_create(n);
    if (!g) return NULL;
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++)
            graph_matrix_add_edge(g, u, v, random_weight());
    return g;
}

// check that two distance matrices are equal
static _Bool same_dist(int *a, int *b, int n) {
    for (int i = 0; i < n * n; i++)
        if (*(a + i) != *(b + i)) return false;
    return true;
}

// average Dijkstra time on matrix graph, returns the last distance matrix
static int *measure_dijkstra_matrix(graph_matrix *g, int iters, double *time) {
    int *result = NULL;
    double total = 0;
    for (int i = 0; i < iters; i++) {
        double t = wtime();
        int *dist = dijkstra_apsp_matrix(g);
        total += wtime() - t;
        if (!dist) return NULL;
        if (i == iters - 1) result = dist;
        else free(dist);
    }
    *time = total / iters;
    return result;
}

// average Floyd-Warshall time on matrix graph, returns the last distance matrix
static int *measure_floyd_matrix(graph_matrix *base, int iters, double *time) {
    int n = base->n;
    int *result = NULL;
    double total = 0;
    for (int i = 0; i < iters; i++) {
        graph_matrix *g = check_alloc(graph_matrix_copy(base));
        double t = wtime();
        floyd_warshall_matrix(g);
        total += wtime() - t;
        if (i == iters - 1) {
            result = check_alloc(malloc((size_t)n * n * sizeof(*result)));
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++)
                    *(result + (size_t)u * n + v) = *(*(g->weight + u) + v);
        }
        graph_matrix_free(g);
    }
    *time = total / iters;
    return result;
}

// average Dijkstra time on adjacency list, returns the last distance matrix
static int *measure_dijkstra_list(graph_list *g, int iters, double *time) {
    int *result = NULL;
    double total = 0;
    for (int i = 0; i < iters; i++) {
        double t = wtime();
        int *dist = dijkstra_apsp_list(g);
        total += wtime() - t;
        if (!dist) return NULL;
        if (i == iters - 1) result = dist;
        else free(dist);
    }
    *time = total / iters;
    return result;
}

// average Floyd-Warshall time on adjacency list, returns the last distance matrix
static int *measure_floyd_list(graph_list *g, int iters, double *time) {
    int *result = NULL;
    double total = 0;
    for (int i = 0; i < iters; i++) {
        double t = wtime();
        int *dist = floyd_warshall_list(g);
        total += wtime() - t;
        if (!dist) return NULL;
        if (i == iters - 1) result = dist;
        else free(dist);
    }
    *time = total / iters;
    return result;
}

// time and memory table for one graph family
static void run_family(char *name, _Bool sparse) {
    printf("# %s graph, average of %d runs\n", name, ITERS);
    printf("n,edges,matrix_b,list_b,output_b,"
           "dijkstra_matrix_s,floyd_matrix_s,dijkstra_list_s,floyd_list_s,"
           "dijkstra_matrix_b,floyd_matrix_b,dijkstra_list_b,floyd_list_b\n");

    for (int i = 0; i < SIZE_COUNT; i++) {
        int n = *(SIZES + i);
        graph_matrix *m = sparse ? make_sparse_matrix(n) : make_complete_matrix(n);
        m = check_alloc(m);
        graph_list *l = check_alloc(graph_list_from_matrix(m));

        int edges = l->edge_count / DIRECTED_PER_EDGE;
        size_t matrix_b = graph_matrix_memory(m);
        size_t list_b = graph_list_memory(l);
        size_t output_b = (size_t)n * n * sizeof(int);
        size_t dijkstra_matrix_b = matrix_b + output_b;
        size_t floyd_matrix_b = matrix_b;
        size_t dijkstra_list_b = list_b + output_b;
        size_t floyd_list_b = list_b + output_b;

        double dijkstra_matrix_time = 0, floyd_matrix_time = 0;
        double dijkstra_list_time = 0, floyd_list_time = 0;
        int *dijkstra_matrix_dist = measure_dijkstra_matrix(m, ITERS,
                                                            &dijkstra_matrix_time);
        int *floyd_matrix_dist = measure_floyd_matrix(m, ITERS,
                                                      &floyd_matrix_time);
        int *dijkstra_list_dist = measure_dijkstra_list(l, ITERS,
                                                        &dijkstra_list_time);
        int *floyd_list_dist = measure_floyd_list(l, ITERS,
                                                  &floyd_list_time);
        if (!dijkstra_matrix_dist || !floyd_matrix_dist ||
            !dijkstra_list_dist || !floyd_list_dist) {
            fprintf(stderr, "Allocation error\n");
            exit(EXIT_FAILURE);
        }

        if (!same_dist(dijkstra_matrix_dist, floyd_matrix_dist, n) ||
            !same_dist(dijkstra_matrix_dist, dijkstra_list_dist, n) ||
            !same_dist(dijkstra_matrix_dist, floyd_list_dist, n)) {
            fprintf(stderr, "%s graph, n = %d: distances differ\n", name, n);
            exit(EXIT_FAILURE);
        }

        printf("%d,%d,%zu,%zu,%zu,%.9f,%.9f,%.9f,%.9f,%zu,%zu,%zu,%zu\n",
               n, edges, matrix_b, list_b, output_b,
               dijkstra_matrix_time, floyd_matrix_time,
               dijkstra_list_time, floyd_list_time,
               dijkstra_matrix_b, floyd_matrix_b,
               dijkstra_list_b, floyd_list_b);
        fflush(stdout);

        free(dijkstra_matrix_dist);
        free(floyd_matrix_dist);
        free(dijkstra_list_dist);
        free(floyd_list_dist);
        graph_matrix_free(m);
        graph_list_free(l);
    }
    printf("\n");
}

int main(int argc, char **argv) {
    srand(RAND_SEED);

    _Bool all = (argc == 1);
    _Bool ran = false;
    for (int i = 1; i < argc; i++) {
        if (strcmp(*(argv + i), "sparse") == 0) {
            run_family("sparse", true);
            ran = true;
        } else if (strcmp(*(argv + i), "dense") == 0) {
            run_family("dense", false);
            ran = true;
        } else {
            fprintf(stderr, "usage: %s [sparse|dense]\n", *argv);
            return EXIT_FAILURE;
        }
    }

    if (all) {
        run_family("sparse", true);
        run_family("dense", false);
        ran = true;
    }
    if (!ran) {
        fprintf(stderr, "usage: %s [sparse|dense]\n", *argv);
        return EXIT_FAILURE;
    }
    return 0;
}
