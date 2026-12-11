import matplotlib.pyplot as plt
import numpy as np

# sparse graph, adjacency list representation, time
data = np.loadtxt("../out/sparse.csv", delimiter=',', skiprows=2)
n = data[:, 0]

plt.figure(figsize=(10, 6))
plt.plot(n, data[:, 7], "s-", color="green", label="Dijkstra", markersize=4,
         linewidth=1.5)
plt.plot(n, data[:, 8], "x--", color="red", label="Floyd-Warshall", markersize=4,
         linewidth=1.5)
plt.title("Разреженный граф, список")
plt.yscale("log")
plt.xticks(n, [str(int(x)) for x in n])
plt.xlabel("Количество вершин")
plt.ylabel("Время выполнения, с")
plt.grid(True, which="both", linestyle="--", linewidth=0.5, color="grey", alpha=0.7)
plt.legend()
plt.tight_layout()
plt.savefig("../out/graph2.png", dpi=175)
plt.close()
