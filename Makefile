CC = gcc
CFLAGS = -Wall -Wextra 
TARGET = server
SRCS = tic-tac-toe.c server_functions.c server.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c tic-tac-toe.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean