CC = gcc
CFLAGS = -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Werror -O2 -pthread

count: count.c letter_count.c letter_count.h
	$(CC) $(CFLAGS) count.c letter_count.c -o count

tsan: count.c letter_count.c letter_count.h
	$(CC) $(CFLAGS) -g -fsanitize=thread count.c letter_count.c -o count_tsan

clean:
	rm -f count count_tsan

.PHONY: tsan clean
