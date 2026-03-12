#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define PERIOD_NS 10000000L // 10 ms
#define CYCLES 50           // 50 cycles

// Function to add nanoseconds to a timespec
void timespec_add_ns(struct timespec *t, long ns) {
    t->tv_nsec += ns;
    while (t->tv_nsec >= 1000000000L) {
        t->tv_nsec -= 1000000000L;
        t->tv_sec++;
    }
}

// Helper: compute difference in nanoseconds
long timespec_diff_ns(struct timespec *a, struct timespec *b) {
    return (a->tv_sec - b->tv_sec) * 1000000000L + (a->tv_nsec - b->tv_nsec);
}

void *normal_task(void *arg) {
    struct timespec next, now;
    long latency_ns;
    FILE *fp = fopen("results_normal.csv", "w");
    if (!fp) {
        perror("File open failed");
        return NULL;
    }

    fprintf(fp, "Cycle,Latency_ns\n");

    clock_gettime(CLOCK_MONOTONIC, &next);

    for (int i = 1; i <= CYCLES; i++) {
        // Compute expected wake time
        timespec_add_ns(&next, PERIOD_NS);

        // Sleep until next expected time
        struct timespec current, sleep_dur;
        clock_gettime(CLOCK_MONOTONIC, &current);
        long diff_ns = timespec_diff_ns(&next, &current);

        if (diff_ns > 0) {
            sleep_dur.tv_sec = diff_ns / 1000000000L;
            sleep_dur.tv_nsec = diff_ns % 1000000000L;
            nanosleep(&sleep_dur, NULL);
        }

        // Measure actual wake-up latency
        clock_gettime(CLOCK_MONOTONIC, &now);
        latency_ns = timespec_diff_ns(&now, &next);

        if (latency_ns < 0)
            latency_ns = 0;

        fprintf(fp, "%d,%ld\n", i, latency_ns);
        printf("Cycle %d latency = %ld ns\n", i, latency_ns);
    }

    fclose(fp);
    printf("\n✅ Data saved to results_normal.csv\n");
    return NULL;
}

int main() {
    pthread_t thread;
    pthread_create(&thread, NULL, normal_task, NULL);
    pthread_join(thread, NULL);
    return 0;
}

