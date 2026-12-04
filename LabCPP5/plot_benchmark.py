import csv
import math
import sys
from collections import defaultdict
from pathlib import Path
import matplotlib.pyplot as plt

CONTAINERS = [("splay_ms", "SplaySet"), ("set_ms", "std::set"), ("unordered_set_ms", "std::unordered_set")]

def slope(xs, ys):
    lx = [math.log(x) for x in xs]
    ly = [math.log(y) for y in ys]
    n = len(lx)
    mx, my = sum(lx) / n, sum(ly) / n
    return sum((a - mx) * (b - my) for a, b in zip(lx, ly)) / sum((a - mx) ** 2 for a in lx)

def main():
    if len(sys.argv) > 1:
        source = Path(sys.argv[1])
    else:
        source = Path("benchmark_full.csv")
        
    if not source.is_file():
        print(f"Error: {source} not found.")
        return 1

    target = source.with_suffix(".png")
    
    data = defaultdict(list)
    with open(source, newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            data[row["pattern"]].append((int(row["records"]), float(row["splay_ms"]), float(row["set_ms"]), float(row["unordered_set_ms"])))

    patterns = sorted(data)
    fig, axes = plt.subplots(1, len(patterns), figsize=(5 * len(patterns), 4), squeeze=False)
    
    print("%-8s %-20s %s" % ("pattern", "container", "p in t ~ N^p"))
    print("-" * 45)

    for axis, pattern in zip(axes[0], patterns):
        rows = sorted(data[pattern])
        sizes = [r[0] for r in rows]
        for index, (_, label) in enumerate(CONTAINERS, start=1):
            times = [r[index] for r in rows]
            axis.plot(sizes, times, marker="o", label=label)
            if len(sizes) >= 2:
                print("%-8s %-20s %.2f" % (pattern, label, slope(sizes, times)))
        
        axis.set_xscale("log")
        axis.set_yscale("log")
        axis.set_title("Insert time: " + pattern)
        axis.set_xlabel("N elements")
        axis.set_ylabel("Time (ms)")
        axis.grid(True, which="both", alpha=0.3)
        axis.legend()

    fig.tight_layout()
    fig.savefig(target, dpi=130)
    print(f"\nSaved: {target}")

if __name__ == "__main__":
    sys.exit(main())