#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <sched.h>
#include <sys/mman.h>
#include <unistd.h>

void timespec_diff(struct timespec *a, struct timespec *b, struct timespec *out) {
    out->tv_sec = a->tv_sec - b->tv_sec;
    out->tv_nsec = a->tv_nsec - b->tv_nsec;
    if (out->tv_nsec < 0) { out->tv_sec--; out->tv_nsec += 1000000000L; }
}

void *rt_thread(void *arg) {
    struct timespec next, now, diff;
    clock_gettime(CLOCK_MONOTONIC, &next);
    const long period_ns = 1000000; // 1 ms period

    printf("Cycle,Latency_ns\n");
    for (int i = 0; i < 10000; ++i) {
        next.tv_nsec += period_ns;
        if (next.tv_nsec >= 1000000000L) { next.tv_nsec -= 1000000000L; next.tv_sec++; }

        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &next, NULL);

        clock_gettime(CLOCK_MONOTONIC, &now);
        timespec_diff(&now, &next, &diff);
        long lateness_ns = diff.tv_sec * 1000000000L + diff.tv_nsec;
        printf("%d,%ld\n", i, lateness_ns);
    }
    return NULL;
}

int main(void) {
    // Lock memory to avoid paging
    if (mlockall(MCL_CURRENT | MCL_FUTURE) != 0)
        perror("mlockall");

    pthread_t thr;
    pthread_attr_t attr;
    struct sched_param p = { .sched_priority = 80 };

    pthread_attr_init(&attr);
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    pthread_attr_setschedparam(&attr, &p);
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);

    if (pthread_create(&thr, &attr, rt_thread, NULL)) {
        perror("pthread_create");
        return 1;
    }

    pthread_join(thr, NULL);
    return 0;
}

