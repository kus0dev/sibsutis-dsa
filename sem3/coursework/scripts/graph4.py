import matplotlib.pyplot as plt
import numpy as np

# total memory with all-pairs result
sparse = np.loadtxt("../out/sparse.csv", delimiter=',', skiprows=2)
dense = np.loadtxt("../out/dense.csv", delimiter=',', skiprows=2)
n = sparse[:, 0]
kb = 1024

plt.figure(figsize=(10, 6))
plt.plot(n, sparse[:, 6] / kb, "s-", color="green", label="Dijkstra, sparse",
         markersize=4, linewidth=1.5)
plt.plot(n, sparse[:, 7] / kb, "x-", color="red", label="Floyd, sparse",
         markersize=4, linewidth=1.5)
plt.plot(n, dense[:, 6] / kb, "o--", color="green", label="Dijkstra, dense",
         markersize=4, linewidth=1.5)
plt.plot(n, dense[:, 7] / kb, "o--", color="red", label="Floyd, dense",
         markersize=4, linewidth=1.5)
plt.title("Граф + результат")
plt.yscale("log")
plt.xticks(n, [str(int(x)) for x in n])
plt.xlabel("Количество вершин")
plt.ylabel("Память, КБ")
plt.grid(True, which="both", linestyle="--", linewidth=0.5, color="grey", alpha=0.7)
plt.legend()
plt.tight_layout()
plt.savefig("../out/graph4.png", dpi=175)
plt.close()
