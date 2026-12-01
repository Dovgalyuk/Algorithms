import sys
import csv
import matplotlib.pyplot as plt

def main():
    if len(sys.argv) < 2:
        print("Usage: python plot_benchmark.py <csv_file>")
        return 1

    n, bf, dp = [], [], []
    with open(sys.argv[1], newline='') as f:
        for row in csv.reader(f):
            if not row or row[0] == 'N': continue
            n.append(int(row[0]))
            bf.append(float(row[1]) if float(row[1]) >= 0 else None)
            dp.append(float(row[2]))

    plt.figure(figsize=(10, 6))
    valid_n = [x for x, y in zip(n, bf) if y is not None]
    valid_bf = [y for y in bf if y is not None]
    plt.plot(valid_n, valid_bf, marker='o', label='Brute Force')
    plt.plot(n, dp, marker='s', label='Dynamic Programming')
    plt.yscale('log')
    plt.xlabel('N (number of numbers)')
    plt.ylabel('Time (ms, log scale)')
    plt.title('Brute Force vs DP')
    plt.grid(True, which="both", alpha=0.3)
    plt.legend()
    plt.savefig(sys.argv[1].replace('.csv', '.png'), dpi=130)
    print("Saved:", sys.argv[1].replace('.csv', '.png'))
    return 0

if __name__ == "__main__":
    sys.exit(main())
