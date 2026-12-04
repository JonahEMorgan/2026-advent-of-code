CC = clang
CFLAGS = -Wall -Wextra -I.. -fblocks -g
LDFLAGS =
LDLIBS = -lBlocksRuntime

TARGET = main

SRCS = main.c ../common.c
OBJS = main.o common.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $(TARGET) $(OBJS) $(LDLIBS)

main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o main.o

common.o: ../common.c
	$(CC) $(CFLAGS) -c ../common.c -o common.o

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean