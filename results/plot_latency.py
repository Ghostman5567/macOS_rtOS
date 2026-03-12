import pandas as pd
import matplotlib.pyplot as plt
import os

# Load CSV
file_path = "results_realtime.csv"

if not os.path.exists(file_path):
    print(f"❌ File not found: {file_path}")
    exit(1)

# Read CSV
data = pd.read_csv(file_path)

# Plot
plt.figure(figsize=(10, 6))
plt.plot(data["Cycle"], data["Latency_ns"], marker='o', linestyle='-', label="Real-Time Mode")

plt.title("Latency vs Cycle (macOS Real-Time Simulation)", fontsize=14)
plt.xlabel("Cycle Number", fontsize=12)
plt.ylabel("Latency (nanoseconds)", fontsize=12)
plt.grid(True)
plt.legend()
plt.tight_layout()

# Save plot as image
plt.savefig("latency_graph.png", dpi=300)
plt.show()

print("✅ Graph saved as 'latency_graph.png' and displayed.")

