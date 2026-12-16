CC = gcc
CFLAGS = -Wall -Wextra -g

CLIENT_SRC = $(wildcard Client/*.c)
SERVER_SRC = $(wildcard Server/*.c) Client/rete.c
HEADERS = $(wildcard Headers/*.h Client/Headers/*.h)

all: client_app server_app

client_app: $(CLIENT_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $(CLIENT_SRC)

server_app: $(SERVER_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $(SERVER_SRC)

clean:
	rm -f client_app server_app

rebuild: clean
	$(MAKE) all

.PHONY: all clean rebuild
