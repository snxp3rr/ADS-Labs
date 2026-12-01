import csv
import matplotlib.pyplot as plt
from collections import defaultdict

points = defaultdict(list)

with open("other/lab3_res.csv", newline="") as f:
    reader = csv.DictReader(f)

    for row in reader:
        algorithm = row["algorithm"]
        case = row["case"]
        length = int(row["length"])
        comparisons = float(row["comparison_count"])
        copies = float(row["copy_count"])

        points[(algorithm, case)].append((length, comparisons, copies))

algorithms = ["insertion", "shell", "natural_merge"]
cases = ["average", "sorted", "reversed"]

for case in cases:
    fig, axes = plt.subplots(1, 2, figsize=(14, 6))

    for algorithm in algorithms:
        values = sorted(points.get((algorithm, case), []))

        if not values:
            continue

        lengths = [item[0] for item in values]
        comparisons = [item[1] for item in values]
        copies = [item[2] for item in values]

        axes[0].plot(lengths, comparisons, marker="o", label=algorithm)
        axes[1].plot(lengths, copies, marker="o", label=algorithm)

    axes[0].set_title(f"{case}: comparison count")
    axes[1].set_title(f"{case}: copy count")

    axes[0].set_xlabel("n")
    axes[0].set_ylabel("comparisons")

    axes[1].set_xlabel("n")
    axes[1].set_ylabel("copies")

    for ax in axes:
        ax.grid(True)
        ax.legend()

    fig.tight_layout()
    fig.savefig(f"lab3_{case}.png", dpi=200)

plt.show()