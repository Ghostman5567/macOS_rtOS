import pandas as pd
import matplotlib.pyplot as plt

# Load and clean CSVs
data_rt = pd.read_csv("realtime.csv", comment='⚠', skip_blank_lines=True)
data_norm = pd.read_csv("results_normal.csv", comment='⚠', skip_blank_lines=True)

data_rt.columns = data_rt.columns.str.strip()
data_norm.columns = data_norm.columns.str.strip()

# Plot with logarithmic Y scale
plt.figure(figsize=(12, 6))
plt.plot(data_norm["Cycle"], data_norm["Latency_ns"], 'x--', label="Normal Mode", alpha=0.7)
plt.plot(data_rt["Cycle"], data_rt["Latency_ns"], 'o-', label="Real-Time Mode", alpha=0.8)

plt.title("Comparison of Normal vs Real-Time Scheduling (macOS)", fontsize=14)
plt.xlabel("Cycle Number", fontsize=12)
plt.ylabel("Latency (nanoseconds, log scale)", fontsize=12)
plt.yscale("log")  # <-- this line fixes your scaling issue
plt.grid(True, which="both", linestyle="--", alpha=0.6)
plt.legend()
plt.tight_layout()
plt.savefig("latency_comparison_log.png", dpi=300)
plt.show()

