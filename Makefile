CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = taxipark
OBJS = main.o taxipark.o ui.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c taxipark.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
