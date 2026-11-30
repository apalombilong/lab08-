#include "letter_count.h"
#include <stdlib.h>

void *threaded_tally(void *arg) {
    tally_arg *a = arg;
    int local[26] = {0};

    for (size_t i = a->start; i < a->end; i++)
        local[a->letters[i] - 'a']++;

    pthread_mutex_lock(a->lock);
    for (int i = 0; i < 26; i++)
        a->counts[i] += local[i];
    pthread_mutex_unlock(a->lock);
    return NULL;
}

void count_letters_threaded(const char *letters, size_t num_chars, int *counts, int num_threads) {
    if (num_threads <= 0)
        return;

    pthread_t threads[num_threads];
    tally_arg args[num_threads];
    pthread_mutex_t lock;

    for (int i = 0; i < 26; i++)
        counts[i] = 0;
    if (pthread_mutex_init(&lock, NULL) != 0)
        abort();

    size_t chunk = num_chars / (size_t)num_threads;
    size_t extra = num_chars % (size_t)num_threads;
    size_t start = 0;
    for (int i = 0; i < num_threads; i++) {
        size_t end = start + chunk + ((size_t)i < extra);
        args[i] = (tally_arg){counts, letters, start, end, &lock};
        if (pthread_create(&threads[i], NULL, threaded_tally, &args[i]) != 0)
            abort();
        start = end;
    }

    for (int i = 0; i < num_threads; i++)
        pthread_join(threads[i], NULL);
    pthread_mutex_destroy(&lock);
}

void count_letters_unthreaded(const char *letters, size_t num_chars, int *counts) {
    for (int i = 0; i < 26; i++)
        counts[i] = 0;
    for (size_t i = 0; i < num_chars; i++)
        counts[letters[i] - 'a']++;
}
