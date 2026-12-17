CC = gcc
CFLAGS = -Wall -Wextra -g -IHeaders -IClient/Headers

# Eseguibili nella cartella principale
CLIENT = client_app
SERVER = server_app

# File sorgenti
CLIENT_SRCS = $(wildcard Client/*.c)
SERVER_SRCS = $(wildcard Server/*.c) Client/rete.c

# File oggetto nelle stesse cartelle dei sorgenti
CLIENT_OBJS = $(CLIENT_SRCS:.c=.o)
SERVER_OBJS = $(SERVER_SRCS:.c=.o)

HEADERS = $(wildcard Headers/*.h Client/Headers/*.h)

.PHONY: all client server clean rebuild

all: $(CLIENT) $(SERVER)

client: $(CLIENT)

server: $(SERVER)

$(CLIENT): $(CLIENT_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(SERVER): $(SERVER_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	find Client Server -type f -name "*.o" -delete
	rm -f $(CLIENT) $(SERVER)

rebuild: clean
	$(MAKE) all
