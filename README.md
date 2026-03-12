# macOS RTOS (Real-Time Scheduling Benchmark)

This project explores and benchmarks real-time scheduling on macOS, comparing standard thread performance with POSIX real-time threads (`SCHED_FIFO`).

## Project Structure

- `normal.c`: A benchmark using standard thread scheduling.
- `realtime_demo.c`: A benchmark using `pthread` with `SCHED_FIFO` and memory locking (`mlockall`).
- `plot_latency.py`: A Python script to visualize the wake-up latency data.
- `results/`: Directory containing CSV results and plots.

## Prerequisites

### C Compiler
You need `gcc` or `clang` (standard with Xcode Command Line Tools).

### Python (for Plotting)
Ensure you have Python installed with the following libraries:
```bash
pip install pandas matplotlib
```

## How to Run

### 1. Compile the benchmarks
```bash
gcc -o normal normal.c
gcc -o realtime realtime_demo.c
```

### 2. Execute
Run the normal benchmark:
```bash
./normal
```

Run the real-time benchmark (requires `sudo` for memory locking and scheduling priority):
```bash
sudo ./realtime
```

### 3. Visualize Results
The C programs generate CSV files. Use the Python script to generate a latency plot:
```bash
python3 plot_latency.py
```

## Core Concepts

- **Task Wake-up Latency**: The difference between the scheduled wake time and the actual time the task begins execution.
- **SCHED_FIFO**: A fixed-priority scheduling policy where the task runs until it blocks or is preempted by a higher-priority task.
- **Memory Locking**: Using `mlockall` to prevent the operating system from swapping the process memory to disk, which is critical for deterministic real-time performance.
