
CC = gcc

CFLAGS = -Wall -Wextra -g -IHeaders -IClient/Headers

# Eseguibili nelle rispettive cartelle
CLIENT = Client/client_app
SERVER = Server/server_app

# File sorgenti
CLIENT_SRCS = $(wildcard Client/*.c)
SERVER_SRCS = Server/Server.c Client/rete.c

# File oggetto nelle stesse cartelle dei sorgenti
CLIENT_OBJS = $(CLIENT_SRCS:.c=.o)
SERVER_OBJS = $(SERVER_SRCS:.c=.o)

.PHONY: all client server clean rebuild

# Compila client e server
all: $(CLIENT) $(SERVER)

# Compila solo il client
client: $(CLIENT)

# Compila solo il server
server: $(SERVER)

# Link del client
$(CLIENT): $(CLIENT_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Link del server
$(SERVER): $(SERVER_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Compilazione dei file .c in .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Elimina tutti i file .o e gli eseguibili
clean:
	find Client Server -type f -name "*.o" -delete
	rm -f $(CLIENT) $(SERVER)

# Pulisce e ricompila tutto
rebuild: clean all
