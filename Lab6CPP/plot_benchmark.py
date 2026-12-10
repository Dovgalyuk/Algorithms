import sys
import csv
import matplotlib.pyplot as plt

def read_csv(path):
    data = {}
    with open(path, newline='') as f:
        for row in csv.reader(f):
            if row: data[int(row[0])] = float(row[1])
    return data

def main():
    if len(sys.argv) < 3: return 1
    bf_data = read_csv(sys.argv[1])
    dp_data = read_csv(sys.argv[2])

    plt.figure(figsize=(10, 6))
    plt.plot(list(bf_data.keys()), list(bf_data.values()), marker='o', label='Brute Force')
    plt.plot(list(dp_data.keys()), list(dp_data.values()), marker='s', label='Dynamic Programming')
    plt.yscale('log')
    plt.xlabel('N (number of numbers)')
    plt.ylabel('Time (ms, log scale)')
    plt.title('Brute Force vs DP')
    plt.grid(True, which="both", alpha=0.3)
    plt.legend()
    plt.savefig("bench.png", dpi=130)
    print("Saved: bench.png")
    return 0

if __name__ == "__main__":
    sys.exit(main())
