import pandas as pd
import matplotlib.pyplot as plt

# Load and clean data
data_rt = pd.read_csv("results.csv", comment='⚠', skip_blank_lines=True)
data_norm = pd.read_csv("results_normal.csv", comment='⚠', skip_blank_lines=True)
data_rt.columns = data_rt.columns.str.strip()
data_norm.columns = data_norm.columns.str.strip()

# Limit to same number of cycles (e.g., 200)
limit = 200
data_rt = data_rt.head(limit)
data_norm = data_norm.head(limit)

# Plot
plt.figure(figsize=(12, 6))
plt.plot(data_norm["Cycle"], data_norm["Latency_ns"], 'x--', label="Normal Mode", alpha=0.7)
plt.plot(data_rt["Cycle"], data_rt["Latency_ns"], 'o-', label="Real-Time Mode", alpha=0.8)

plt.title("Latency Comparison: Normal vs Real-Time Scheduling (macOS)", fontsize=14)
plt.xlabel("Cycle Number", fontsize=12)
plt.ylabel("Latency (nanoseconds)", fontsize=12)
plt.grid(True, linestyle="--", alpha=0.6)
plt.legend()
plt.tight_layout()
plt.savefig("latency_comparison_trimmed.png", dpi=300)
plt.show()

