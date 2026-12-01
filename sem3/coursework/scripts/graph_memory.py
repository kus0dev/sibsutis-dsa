import matplotlib.pyplot as plt
import numpy as np

# handle data
sparse = np.loadtxt("../out/sparse.csv", delimiter=',', skiprows=2)
dense = np.loadtxt("../out/dense.csv", delimiter=',', skiprows=2)

n = sparse[:, 0]
kb = 1024

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

# input graph memory
ax1.plot(n, sparse[:, 4] / kb, "s-", color="black", label="matrix", markersize=4,
         linewidth=1.5)
ax1.plot(n, sparse[:, 5] / kb, "x-", color="green", label="list, sparse",
         markersize=4, linewidth=1.5)
ax1.plot(n, dense[:, 5] / kb, "o-", color="red", label="list, dense",
         markersize=4, linewidth=1.5)
ax1.set_title("Входной граф")
ax1.set_yscale("log")
ax1.set_xticks(n)
ax1.set_xticklabels([str(int(x)) for x in n])
ax1.set_xlabel("Количество вершин")
ax1.set_ylabel("Память, КБ")
ax1.grid(True, which="both", linestyle="--", linewidth=0.5, color="grey", alpha=0.7)
ax1.legend()

# total memory with all-pairs result
ax2.plot(n, sparse[:, 6] / kb, "s-", color="green", label="Dijkstra, sparse",
         markersize=4, linewidth=1.5)
ax2.plot(n, sparse[:, 7] / kb, "x-", color="red", label="Floyd, sparse",
         markersize=4, linewidth=1.5)
ax2.plot(n, dense[:, 6] / kb, "o--", color="green", label="Dijkstra, dense",
         markersize=4, linewidth=1.5)
ax2.plot(n, dense[:, 7] / kb, "o--", color="red", label="Floyd, dense",
         markersize=4, linewidth=1.5)
ax2.set_title("Граф + результат")
ax2.set_yscale("log")
ax2.set_xticks(n)
ax2.set_xticklabels([str(int(x)) for x in n])
ax2.set_xlabel("Количество вершин")
ax2.set_ylabel("Память, КБ")
ax2.grid(True, which="both", linestyle="--", linewidth=0.5, color="grey", alpha=0.7)
ax2.legend()

plt.tight_layout()
plt.savefig("../out/graph_memory.png", dpi=175)
plt.close()
