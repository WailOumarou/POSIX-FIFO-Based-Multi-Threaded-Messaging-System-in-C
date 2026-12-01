CC = gcc
CFLAGS = -Wall -Wextra -pthread

all: sohbet

sohbet: sohbet.c
	$(CC) $(CFLAGS) -o sohbet sohbet.c

clean:
	rm -f sohbet /tmp/fifo_ab /tmp/fifo_ba
