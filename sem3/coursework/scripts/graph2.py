import matplotlib.pyplot as plt
import numpy as np

# dense graph time
dense = np.loadtxt("../out/dense.csv", delimiter=',', skiprows=2)
n = dense[:, 0]

plt.figure(figsize=(10, 6))
plt.plot(n, dense[:, 2], "s-", color="green", label="Dijkstra", markersize=4,
         linewidth=1.5)
plt.plot(n, dense[:, 3], "x-", color="red", label="Floyd-Warshall", markersize=4,
         linewidth=1.5)
plt.title("Плотный граф")
plt.yscale("log")
plt.xticks(n, [str(int(x)) for x in n])
plt.xlabel("Количество вершин")
plt.ylabel("Время выполнения, с")
plt.grid(True, which="both", linestyle="--", linewidth=0.5, color="grey", alpha=0.7)
plt.legend()
plt.tight_layout()
plt.savefig("../out/graph2.png", dpi=175)
plt.close()
