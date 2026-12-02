# Coursework: All-Pairs Shortest Path

## Task

**Selected Variant:** Task 2, Variant 31 — Dijkstra's and Floyd-Warshall algorithms used to find the shortest path from all vertices to all vertices (All-Pairs Shortest Path).

Implement both algorithms in C. Compare their efficiency on sparse and dense graphs with different numbers of vertices, measure execution time and memory usage, and include the results in the report.

## Requirements

1. Research and implement the selected algorithms in C, conduct an experimental study, and include the results in the report.
2. Write a report according to the template.
3. Create a 3-5 minute presentation about the algorithms, their efficiency, and applicability depending on the dataset.

## Functions

Graph functions in `graph.{h,c}`:
- `graph_matrix *graph_matrix_create(int n);`
- `void graph_matrix_free(graph_matrix *g);`
- `graph_matrix *graph_matrix_copy(graph_matrix *g);`
- `void graph_matrix_add_edge(graph_matrix *g, int u, int v, int w);`
- `size_t graph_matrix_memory(graph_matrix *g);`
- `graph_list *graph_list_create(int n);`
- `void graph_list_free(graph_list *g);`
- `_Bool graph_list_add_edge(graph_list *g, int u, int v, int w);`
- `size_t graph_list_memory(graph_list *g);`
- `graph_list *graph_list_from_matrix(graph_matrix *g);`

Dijkstra functions in `dijkstra.{h,c}`:
- `int *dijkstra_list(graph_list *g, int src);`
- `int *dijkstra_apsp(graph_list *g);`

Floyd-Warshall function in `floyd.{h,c}`:
- `void floyd_warshall(graph_matrix *g);`

The binary heap is in `minheap.{h,c}`. It stores a distance as the key and a vertex number as the value. A shorter distance adds a new pair to the heap, and old pairs are skipped later. This is the lazy version of `decrease_key`, so the heap does not need to find and update old entries.

`floyd_warshall` works in place: the adjacency matrix becomes the distance matrix. A zero between different vertices means "no edge" and is replaced by `INF` before the main loops.

## Experimental Research

- Sparse graph: a random connected graph with average degree 4. It is built from a random spanning tree and additional random edges, weights in `[1; 100]`.
- Dense graph: a complete graph with weights in `[1; 100]`.
- Number of vertices: `100`, `200`, `400`, `800`.
- Execution time is the average of 5 runs, `gcc -O0`.
- Memory is measured for the graph and the all-pairs result. Dijkstra stores the adjacency list and an `n x n` distance matrix. Floyd-Warshall stores the adjacency matrix and writes the result into it, so its graph memory is also its result memory.
- Dijkstra also allocates `dist`, `used` and a heap for one source. These arrays are `O(V)`, but the lazy heap can grow up to `O(E)` pairs in the worst case.
- Both algorithms are run on every graph and their distance matrices are compared. They are equal in all experiments.

Run commands:
```
make
mkdir -p out
./build/bin/coursework sparse > out/sparse.csv
./build/bin/coursework dense > out/dense.csv
cd scripts
python3 graph1.py
python3 graph2.py
python3 graph3.py
python3 graph4.py
```

The scripts save `out/graph1.png`, `out/graph2.png`, `out/graph3.png` and `out/graph4.png`.

## Complexity

Let V be the number of vertices and E the number of edges.

- Floyd-Warshall: `O(V^3)` time and `O(V^2)` memory. The matrix is processed in place.
- Dijkstra from one source: `O((V + E) log V)` time with a binary heap. For all vertices this is `O(V (V + E) log V)`.
- Sparse graph (`E = O(V)`): Dijkstra APSP is `O(V^2 log V)`, Floyd-Warshall is `O(V^3)`. Dijkstra should win.
- Dense graph (`E = O(V^2)`): Dijkstra APSP is `O(V^3 log V)`, Floyd-Warshall is `O(V^3)`. Floyd-Warshall should win because it has a smaller constant and simple sequential memory access.
- Dijkstra memory: `O(V + E)` for the list, `O(V^2)` for the result, and `O(V + E)` extra for the lazy heap. Floyd-Warshall memory: `O(V^2)`.
- Dijkstra needs non-negative edge weights. Floyd-Warshall also works with negative edges if there is no negative cycle.

## Results

`gcc -O0`, average of 5 runs. Time in seconds.

**Sparse graph** (average degree 4)

| n | edges | Dijkstra | Floyd-Warshall | Floyd / Dijkstra |
|---:|---:|---:|---:|---:|
| 100 | 200 | 0.001509 | 0.002305 | 1.53 |
| 200 | 400 | 0.006910 | 0.017778 | 2.57 |
| 400 | 800 | 0.030992 | 0.133026 | 4.29 |
| 800 | 1,600 | 0.135739 | 1.069593 | 7.88 |

**Dense graph** (complete)

| n | edges | Dijkstra | Floyd-Warshall | Dijkstra / Floyd |
|---:|---:|---:|---:|---:|
| 100 | 4,950 | 0.011075 | 0.003005 | 3.69 |
| 200 | 19,900 | 0.083263 | 0.022220 | 3.75 |
| 400 | 79,800 | 1.075670 | 0.165558 | 6.50 |
| 800 | 319,600 | 28.713487 | 1.264846 | 22.70 |

**Memory** (bytes)

| n | matrix | list sparse | Dijkstra sparse | list dense | Dijkstra dense |
|---:|---:|---:|---:|---:|---:|
| 100 | 40,816 | 7,216 | 47,216 | 159,216 | 199,216 |
| 200 | 161,616 | 14,416 | 174,416 | 638,416 | 798,416 |
| 400 | 643,216 | 28,816 | 668,816 | 2,556,816 | 3,196,816 |
| 800 | 2,566,416 | 57,616 | 2,617,616 | 10,233,616 | 12,793,616 |

`Dijkstra sparse` and `Dijkstra dense` are the adjacency list plus the `n x n` result matrix. Floyd-Warshall uses only the matrix column, because the result is written in place.

On sparse graphs Dijkstra is faster at every size, and the gap grows with `n`: 1.53 times at 100 vertices and 7.88 times at 800. Floyd-Warshall always performs `V^3` checks, so it cannot use the small number of edges.

On dense graphs Floyd-Warshall is faster at every size: 3.69 times at 100 vertices and 22.70 times at 800. Dijkstra scans all edges from every vertex and also pays for heap operations, which gives the extra `log V` factor.

The result depends mostly on density, not only on the number of vertices. At 100 vertices Dijkstra is already faster on the sparse graph, while Floyd-Warshall is faster on the dense graph. At 800 vertices the difference is much larger in both cases.

For memory, the sparse list is much smaller than the matrix (57,616 B vs 2,566,416 B at 800 vertices), but the `n x n` result dominates the total, so the total memory of both algorithms is close. On the dense graph the list is larger than the matrix (10,233,616 B vs 2,566,416 B), and Dijkstra needs about 5 times more total memory.

Time and memory graphs are in `out/graph1.png`, `out/graph2.png`, `out/graph3.png` and `out/graph4.png`.

Conclusion: repeated Dijkstra is the better choice for sparse graphs. Floyd-Warshall is the better choice for dense graphs. For intermediate density the choice depends on the constants and on whether the graph is already stored as a matrix or as a list.

## Review Questions

- What is the All-Pairs Shortest Path problem?
- Main steps of Dijkstra's algorithm.
- Main steps of the Floyd-Warshall algorithm.
- Computational complexity of both algorithms.
- Why does graph density change the better algorithm?
- Limitations of Dijkstra's algorithm.
- How does the graph representation affect time and memory?
- When is it better to run Dijkstra from every vertex instead of Floyd-Warshall?
