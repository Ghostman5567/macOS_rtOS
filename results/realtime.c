#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <mach/mach_time.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_CYCLES 10000

// Function to get current time in nanoseconds using mach_absolute_time()
static inline uint64_t get_time_ns() {
    static mach_timebase_info_data_t info = {0};
    if (info.denom == 0) {
        mach_timebase_info(&info);
    }
    uint64_t t = mach_absolute_time();
    return t * info.numer / info.denom;
}

int main() {
    FILE *fp = fopen("results.csv", "w");
    if (!fp) {
        perror("Failed to open file");
        return 1;
    }

    fprintf(fp, "Cycle,Latency_ns\n");

    uint64_t start, end, latency;
    struct timespec interval = {0, 1000000}; // 1ms target period (1,000,000 ns)

    printf("Running latency test for %d cycles...\n", NUM_CYCLES);

    for (int i = 0; i < NUM_CYCLES; i++) {
        start = get_time_ns();

        // Sleep for the target period
        nanosleep(&interval, NULL);

        end = get_time_ns();

        latency = (end - start) - 1000000;  // Expected delay - actual delay
        if ((int64_t)latency < 0) latency = 0;  // prevent negatives

        fprintf(fp, "%d,%llu\n", i, (unsigned long long)latency);
    }

    fclose(fp);
    printf("Latency results saved to results_macos.csv\n");
    return 0;
}

