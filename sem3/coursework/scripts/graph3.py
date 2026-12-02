import matplotlib.pyplot as plt
import numpy as np

# input graph memory
sparse = np.loadtxt("../out/sparse.csv", delimiter=',', skiprows=2)
dense = np.loadtxt("../out/dense.csv", delimiter=',', skiprows=2)
n = sparse[:, 0]
kb = 1024

plt.figure(figsize=(10, 6))
plt.plot(n, sparse[:, 4] / kb, "s-", color="black", label="matrix", markersize=4,
         linewidth=1.5)
plt.plot(n, sparse[:, 5] / kb, "x-", color="green", label="list, sparse",
         markersize=4, linewidth=1.5)
plt.plot(n, dense[:, 5] / kb, "o-", color="red", label="list, dense",
         markersize=4, linewidth=1.5)
plt.title("Входной граф")
plt.yscale("log")
plt.xticks(n, [str(int(x)) for x in n])
plt.xlabel("Количество вершин")
plt.ylabel("Память, КБ")
plt.grid(True, which="both", linestyle="--", linewidth=0.5, color="grey", alpha=0.7)
plt.legend()
plt.tight_layout()
plt.savefig("../out/graph3.png", dpi=175)
plt.close()
