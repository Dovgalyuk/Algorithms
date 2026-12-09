import matplotlib.pyplot as plt
import csv

n_brute, t_brute = [], []
n_dp, t_dp = [], []

with open('results.csv', 'r') as f:
    reader = csv.DictReader(f, delimiter=';')
    for row in reader:
        n = int(row['N'])
        if row['BruteForce_Time_us'] != '-1':
            n_brute.append(n)
            t_brute.append(int(row['BruteForce_Time_us']))
        if row['DP_Time_us'] != '-1':
            n_dp.append(n)
            t_dp.append(int(row['DP_Time_us']))

plt.figure(figsize=(12, 5))

plt.subplot(1, 2, 1)
plt.plot(n_brute, t_brute, marker='o', color='red', label='Brute Force O(2^N)')
plt.title('Brute Force (Exponential)')
plt.xlabel('String Length (N)')
plt.ylabel('Time (us)')
plt.grid(True)
plt.legend()

plt.subplot(1, 2, 2)
plt.plot(n_dp, t_dp, marker='s', color='blue', label='DP O(N^2)')
plt.title('Dynamic Programming (Polynomial)')
plt.xlabel('String Length (N)')
plt.ylabel('Time (us)')
plt.grid(True)
plt.legend()

plt.tight_layout()
plt.savefig('plot_lab6.png')
plt.show()