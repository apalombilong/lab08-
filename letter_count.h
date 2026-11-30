#ifndef LETTER_COUNT_H
#define LETTER_COUNT_H
#include <pthread.h>
#include <stddef.h>

typedef struct {
    int *counts;
    const char *letters;
    size_t start, end;
    pthread_mutex_t *lock;
} tally_arg;

void *threaded_tally(void *arg);
void count_letters_threaded(const char *letters, size_t num_chars, int *counts, int num_threads);
void count_letters_unthreaded(const char *letters, size_t num_chars, int *counts);
#endif
