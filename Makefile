CC = clang
CFLAGS = -Wall -Wextra -Iinclude -O2

SRCS = src/driver_uart.c src/ring_buffer.c src/telemetry_parser.c main.c
OBJS = $(SRCS:.c=.o)
TARGET = driver_app

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
