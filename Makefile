CC = gcc

CFLAGS = -Wall -Wextra -Iprotocols -g -O0 -fsanitize=address -fno-omit-frame-pointer
LDFLAGS = -lwayland-client -lsystemd

SRC = client.c river-control-unstable-v1.c river-status-unstable-v1.c river_config.c dbus_config.c subscribe.c

TARGET = client

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
