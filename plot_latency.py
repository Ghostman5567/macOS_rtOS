import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("results/latency_data.csv")
df["Latency_us"] = df["Latency_ns"] / 1000.0

plt.figure(figsize=(8,5))
plt.plot(df["Cycle"], df["Latency_us"], linewidth=0.8)
plt.xlabel("Cycle")
plt.ylabel("Latency (µs)")
plt.title("MacOS Real-Time Simulation: Task Wake-up Latency")
plt.grid(True)
plt.tight_layout()
plt.savefig("results/latency_plot.png", dpi=200)
print("Plot saved to results/latency_plot.png")

