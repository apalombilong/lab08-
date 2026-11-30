#include "letter_count.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s NUM_THREADS NUM_CHARS\n", argv[0]);
        return 1;
    }
    int threads = atoi(argv[1]);
    size_t n = strtoull(argv[2], NULL, 10);
    if (threads <= 0 || n == 0)
        return 1;

    char *letters = malloc(n);
    if (!letters)
        return 1;
    for (size_t i = 0; i < n; i++)
        letters[i] = 'a' + rand() % 26;

    int serial[26], parallel[26];
    double start = now();
    count_letters_unthreaded(letters, n, serial);
    double serial_time = now() - start;
    start = now();
    count_letters_threaded(letters, n, parallel, threads);
    double parallel_time = now() - start;

    int correct = memcmp(serial, parallel, sizeof serial) == 0;
    printf("Counts %s\nUnthreaded: %.6f s\nThreaded: %.6f s\n",
           correct ? "match" : "differ", serial_time, parallel_time);
    free(letters);
    return !correct;
}
