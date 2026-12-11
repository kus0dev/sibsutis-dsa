# Coursework: All-Pairs Shortest Path

## Task

**Selected Variant:** Task 2, Variant 31 — Dijkstra's and Floyd-Warshall algorithms used to find the shortest path from all vertices to all vertices (All-Pairs Shortest Path).

Implement both algorithms in C. Compare their efficiency on sparse and dense graphs with different numbers of vertices, measure execution time and memory usage, and include the results in the report.

The algorithms are implemented for both graph representations:

- **matrix approach:** Dijkstra on an adjacency matrix and Floyd-Warshall on an adjacency matrix;
- **list approach:** Dijkstra on an adjacency list and Floyd-Warshall on an adjacency list.

Algorithms are compared only inside the same representation: matrix with matrix, list with list.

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
- `int *dijkstra_matrix(graph_matrix *g, int src);`
- `int *dijkstra_list(graph_list *g, int src);`
- `int *dijkstra_apsp_matrix(graph_matrix *g);`
- `int *dijkstra_apsp_list(graph_list *g);`

Floyd-Warshall functions in `floyd.{h,c}`:
- `void floyd_warshall_matrix(graph_matrix *g);`
- `int *floyd_warshall_list(graph_list *g);`

The binary heap is in `minheap.{h,c}`. It stores a distance as the key and a vertex number as the value. A shorter distance adds a new pair to the heap, and old pairs are skipped later. This is the lazy version of `decrease_key`, so the heap does not need to find and update old entries.

`floyd_warshall_matrix` works in place: the adjacency matrix becomes the distance matrix. A zero between different vertices means "no edge" and is replaced by `INF` before the main loops. `floyd_warshall_list` first builds an `n x n` distance matrix from the adjacency list, then runs the same triple loop and returns the result.

## Experimental Research

- Sparse graph: a random connected graph with average degree 4. It is built from a random spanning tree and additional random edges, weights in `[1; 100]`.
- Dense graph: a complete graph with weights in `[1; 100]`.
- Number of vertices: `100`, `200`, `400`, `800`.
- Execution time is the average of 5 runs, `gcc -O0`.
- Four variants are measured on every graph: Dijkstra matrix, Floyd matrix, Dijkstra list, Floyd list.
- All four distance matrices are compared with each other. They are equal in all experiments.
- Memory is measured for the graph and the all-pairs result. Matrix Dijkstra stores the matrix and a separate `n x n` result. Matrix Floyd-Warshall writes the result into the matrix. List Dijkstra and list Floyd-Warshall both store the list and a separate `n x n` result.
- Dijkstra also allocates `dist`, `used` and a heap for one source. These arrays are `O(V)`, but the lazy heap can grow up to `O(E)` pairs in the worst case.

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
python3 graph5.py
python3 graph6.py
python3 graph7.py
python3 graph8.py
```

The scripts save `out/graph1.png` ... `out/graph8.png`: time and memory graphs for matrix and list representations, separately for sparse and dense graphs.

## Complexity

Let V be the number of vertices and E be the number of edges.

**Matrix representation**

- Dijkstra from one source with a heap and a full row scan: `O(V^2 + E log V)` time, or `O(V^2)` per source in a dense matrix. For all vertices: `O(V^3 + V E log V)`.
- Floyd-Warshall on the matrix: `O(V^3)` time.
- Dijkstra needs the input matrix and a separate result matrix: `O(V^2)` plus `O(V^2)`. Floyd-Warshall writes the result in place: `O(V^2)`.
- On a sparse graph the matrix itself is redundant: both algorithms still process `V^2` cells, so the matrix approach does not benefit from the small number of edges.

**List representation**

- Dijkstra from one source: `O((V + E) log V)` time; for all vertices: `O(V (V + E) log V)`.
- Floyd-Warshall builds an `n x n` distance matrix from the list and then runs `O(V^3)` loops.
- Dijkstra stores the list, the result matrix and auxiliary arrays: `O(V + E + V^2)`.
- Floyd-Warshall stores the list and the result matrix: `O(V + E + V^2)`.
- On a sparse graph Dijkstra uses only the existing edges. On a dense graph the list contains `2E = O(V^2)` nodes, and Dijkstra pays for many heap operations.

Dijkstra needs non-negative edge weights. Floyd-Warshall also works with negative edges if there is no negative cycle.

## Results

`gcc -O0`, average of 5 runs. Time in seconds.

**Sparse graph, matrix representation** (average degree 4)

| n | edges | Dijkstra matrix | Floyd matrix | Dijkstra / Floyd |
|---:|---:|---:|---:|---:|
| 100 | 200 | 0.003928 | 0.002317 | 1.70 |
| 200 | 400 | 0.024975 | 0.018909 | 1.32 |
| 400 | 800 | 0.174384 | 0.140895 | 1.24 |
| 800 | 1,600 | 1.398572 | 1.183667 | 1.18 |

**Sparse graph, list representation** (average degree 4)

| n | edges | Dijkstra list | Floyd list | Floyd / Dijkstra |
|---:|---:|---:|---:|---:|
| 100 | 200 | 0.001545 | 0.002372 | 1.53 |
| 200 | 400 | 0.007196 | 0.018969 | 2.64 |
| 400 | 800 | 0.032153 | 0.138088 | 4.29 |
| 800 | 1,600 | 0.138509 | 1.145816 | 8.27 |

**Dense graph, matrix representation** (complete)

| n | edges | Dijkstra matrix | Floyd matrix | Dijkstra / Floyd |
|---:|---:|---:|---:|---:|
| 100 | 4,950 | 0.008995 | 0.003073 | 2.93 |
| 200 | 19,900 | 0.050992 | 0.022413 | 2.28 |
| 400 | 79,800 | 0.302184 | 0.173321 | 1.74 |
| 800 | 319,600 | 2.046926 | 1.388095 | 1.47 |

**Dense graph, list representation** (complete)

| n | edges | Dijkstra list | Floyd list | Dijkstra / Floyd |
|---:|---:|---:|---:|---:|
| 100 | 4,950 | 0.011611 | 0.003306 | 3.51 |
| 200 | 19,900 | 0.086924 | 0.024738 | 3.51 |
| 400 | 79,800 | 3.742601 | 0.176940 | 21.15 |
| 800 | 319,600 | 31.220028 | 1.319062 | 23.67 |

**Memory, matrix representation** (bytes)

| n | matrix | Dijkstra total | Floyd total |
|---:|---:|---:|---:|
| 100 | 40,816 | 80,816 | 40,816 |
| 200 | 161,616 | 321,616 | 161,616 |
| 400 | 643,216 | 1,283,216 | 643,216 |
| 800 | 2,566,416 | 5,126,416 | 2,566,416 |

**Memory, list representation** (bytes)

| n | list sparse | Dijkstra sparse | Floyd sparse | list dense | Dijkstra dense | Floyd dense |
|---:|---:|---:|---:|---:|---:|---:|
| 100 | 7,216 | 47,216 | 47,216 | 159,216 | 199,216 | 199,216 |
| 200 | 14,416 | 174,416 | 174,416 | 638,416 | 798,416 | 798,416 |
| 400 | 28,816 | 668,816 | 668,816 | 2,556,816 | 3,196,816 | 3,196,816 |
| 800 | 57,616 | 2,617,616 | 2,617,616 | 10,233,616 | 12,793,616 | 12,793,616 |

On the sparse graph the list approach is much better than the matrix approach. Dijkstra list is the fastest variant: at 800 vertices it takes 0.138509 s, while the fastest matrix variant (Floyd matrix) takes 1.183667 s. Inside the matrix representation Floyd-Warshall is faster at every size, because matrix Dijkstra still scans all `V^2` cells from every source and pays for heap operations.

On the dense graph the matrix representation is faster and smaller than the list representation for Dijkstra. Floyd-Warshall on the list is the fastest variant at 800 vertices (1.319062 s), but it uses 12,793,616 bytes, while matrix Floyd-Warshall uses 2,566,416 bytes and takes 1.388095 s. Dijkstra list is the slowest dense variant: 31.220028 s, about 23.67 times slower than Floyd list.

The results show that the classical rule "Dijkstra for sparse, Floyd-Warshall for dense" is true only when the graph representation is also taken into account. For a list representation Dijkstra wins on sparse graphs and Floyd-Warshall wins on dense graphs. For a matrix representation Floyd-Warshall wins on both graph types, because the matrix itself makes sparse storage and sparse traversal impossible.

## Conclusion

- If the graph is sparse and stored as an adjacency list, repeated Dijkstra is the best choice.
- If the graph is dense and stored as a matrix, Floyd-Warshall is the best choice: it is faster and needs only one matrix.
- If the graph is dense and stored as a list, Floyd-Warshall is still faster, but the list takes much more memory than the matrix.
- Matrix Dijkstra is not competitive for APSP: the matrix forces a full row scan from every vertex, and the result needs a second `V^2` matrix.

## Review Questions

- What is the All-Pairs Shortest Path problem?
- Main steps of Dijkstra's algorithm.
- Main steps of the Floyd-Warshall algorithm.
- Computational complexity of both algorithms for matrix and list representations.
- Why does graph density change the better algorithm?
- Why does the graph representation change the result of the comparison?
- Limitations of Dijkstra's algorithm.
- When is it better to run Dijkstra from every vertex instead of Floyd-Warshall?
