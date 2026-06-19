CC = gcc
CFLAGS = -Wall -pthread -O2
TARGETS = teste1_deadlock teste2_no_deadlock teste3_timeout teste4_three_threads

all: $(TARGETS)

teste1_deadlock: teste1_deadlock.c
	$(CC) $(CFLAGS) teste1_deadlock.c -o teste1_deadlock

teste2_no_deadlock: teste2_no_deadlock.c
	$(CC) $(CFLAGS) teste2_no_deadlock.c -o teste2_no_deadlock

teste3_timeout: teste3_timeout.c
	$(CC) $(CFLAGS) teste3_timeout.c -o teste3_timeout

teste4_three_threads: teste4_three_threads.c
	$(CC) $(CFLAGS) teste4_three_threads.c -o teste4_three_threads

clean:
	rm -f $(TARGETS)
