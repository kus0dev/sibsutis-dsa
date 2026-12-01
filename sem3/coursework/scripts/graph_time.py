import matplotlib.pyplot as plt
import numpy as np

# handle data
sparse = np.loadtxt("../out/sparse.csv", delimiter=',', skiprows=2)
dense = np.loadtxt("../out/dense.csv", delimiter=',', skiprows=2)

n = sparse[:, 0]

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

# sparse graph
ax1.plot(n, sparse[:, 2], "s-", color="green", label="Dijkstra", markersize=4,
         linewidth=1.5)
ax1.plot(n, sparse[:, 3], "x-", color="red", label="Floyd-Warshall", markersize=4,
         linewidth=1.5)
ax1.set_title("Разреженный граф")
ax1.set_yscale("log")
ax1.set_xticks(n)
ax1.set_xticklabels([str(int(x)) for x in n])
ax1.set_xlabel("Количество вершин")
ax1.set_ylabel("Время выполнения, с")
ax1.grid(True, which="both", linestyle="--", linewidth=0.5, color="grey", alpha=0.7)
ax1.legend()

# dense graph
ax2.plot(n, dense[:, 2], "s-", color="green", label="Dijkstra", markersize=4,
         linewidth=1.5)
ax2.plot(n, dense[:, 3], "x-", color="red", label="Floyd-Warshall", markersize=4,
         linewidth=1.5)
ax2.set_title("Плотный граф")
ax2.set_yscale("log")
ax2.set_xticks(n)
ax2.set_xticklabels([str(int(x)) for x in n])
ax2.set_xlabel("Количество вершин")
ax2.set_ylabel("Время выполнения, с")
ax2.grid(True, which="both", linestyle="--", linewidth=0.5, color="grey", alpha=0.7)
ax2.legend()

plt.tight_layout()
plt.savefig("../out/graph_time.png", dpi=175)
plt.close()
