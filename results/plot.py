import pandas as pd
import matplotlib.pyplot as plt

data_rt = pd.read_csv("realtime.csv")
data_norm = pd.read_csv("results_normal.csv")

plt.figure(figsize=(10, 6))
plt.plot(data_norm["Cycle"], data_norm["Latency_ns"], label="Normal Mode", linestyle='--', marker='x')
plt.plot(data_rt["Cycle"], data_rt["Latency_ns"], label="Real-Time Mode", linestyle='-', marker='o')

plt.title("Comparison of Normal vs Real-Time Scheduling (macOS)", fontsize=14)
plt.xlabel("Cycle Number", fontsize=12)
plt.ylabel("Latency (nanoseconds)", fontsize=12)
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig("latency_comparison.png", dpi=300)
plt.show()
print("✅ Graph saved as 'latency_comparison.png'")

