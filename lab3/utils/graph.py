import csv
import math
import matplotlib.pyplot as plt
from collections import defaultdict

points = defaultdict(list)
with open("other/lab3_res.csv", newline="") as f:
    for row in csv.DictReader(f):
        points[(row["algorithm"], row["case"])].append(
            (int(row["length"]),
             float(row["comparison_count"]),
             float(row["copy_count"]))
        )

algorithms = ["insertion", "shell", "natural_merge"]
cases = ["average", "sorted", "reversed"]
colors = {"insertion": "tab:blue", "shell": "tab:orange", "natural_merge": "tab:green"}

for case in cases:
    fig, axes = plt.subplots(1, 2, figsize=(15, 6))
    for metric, ax, title in [(1, axes[0], "comparisons"), (2, axes[1], "copies")]:
        for alg in algorithms:
            vals = sorted(points.get((alg, case), []))
            if not vals:
                continue
            xs = [v[0] for v in vals]
            ys = [v[metric] for v in vals]
            ax.plot(xs, ys, marker="o", color=colors[alg], label=alg)
            # теоретические ориентиры
            if metric == 1:
                ax.plot(xs, [x*math.log2(max(x,2)) for x in xs], "--",
                        color=colors[alg], alpha=0.4, linewidth=1)
        ax.set_xscale("log"); ax.set_yscale("log")
        ax.set_xlabel("n (log)"); ax.set_ylabel(title + " (log)")
        ax.set_title(f"{case}: {title} [log-log]"); ax.grid(True, which="both")
        ax.legend()
    fig.tight_layout()
    fig.savefig(f"lab3_{case}_log.png", dpi=200)