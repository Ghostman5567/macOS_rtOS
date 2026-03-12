#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
#include <mach/mach_time.h>
#include <sys/mman.h>
#include <time.h>

#define NS_PER_SEC 1000000000ULL

static double timebase = 0.0;
static uint64_t start_time = 0;

// Get current time in nanoseconds using macOS mach_absolute_time()
uint64_t now_ns() {
    return (uint64_t)((mach_absolute_time() - start_time) * timebase);
}

// Busy-wait until target time (for high precision)
void sleep_until(uint64_t target_ns) {
    while (now_ns() < target_ns) {
        sched_yield();
    }
}

void *rt_thread(void *arg) {
    uint64_t period_ns = 1000000ULL; // 1 ms cycle
    uint64_t next = now_ns() + period_ns;

    printf("Cycle,Latency_ns\n");
    fflush(stdout);

    for (int i = 0; i < 10000; i++) {
        sleep_until(next);
        uint64_t actual = now_ns();
        long lateness = (long)(actual - next);
        printf("%d,%ld\n", i, lateness);

        // Show progress every 1000 cycles (≈1 second)
        if (i % 1000 == 0 && i != 0) {
            fprintf(stderr, "Progress: %d / 10000 cycles done...\n", i);
        }

        next += period_ns;
    }

    fprintf(stderr, "✅ Real-time test complete. Data written.\n");
    return NULL;
}

int main() {
    // Initialize macOS high-resolution timer
    mach_timebase_info_data_t info;
    mach_timebase_info(&info);
    timebase = (double)info.numer / (double)info.denom; // ns per tick
    start_time = mach_absolute_time();

#ifdef __APPLE__
    printf("⚠️  Warning: mlockall() not supported on macOS — skipping memory lock.\n");
#else
    if (mlockall(MCL_CURRENT | MCL_FUTURE) != 0)
        perror("mlockall");
#endif

    pthread_t thr;
    pthread_attr_t attr;
    struct sched_param param = { .sched_priority = 80 };

    pthread_attr_init(&attr);
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    pthread_attr_setschedparam(&attr, &param);
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);

    if (pthread_create(&thr, &attr, rt_thread, NULL)) {
        perror("pthread_create");
        return 1;
    }

    pthread_join(thr, NULL);
    return 0;
}

