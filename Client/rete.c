/*
* Lo scopo di rete.c è far scambiare messaggi tra client e server
*/
#ifndef RETE_C
#define RETE_C

#include <stdio.h>
#include <sys/socket.h>
#include "./clientHeaders/rete.h"

/*
 * INVIA un messaggio
 * dprintf scrive sulla socket
 */
int invia(int fd, const char *riga) {
    return dprintf(fd, "%s\n", riga) < 0 ? -1 : 0; // Se negativo, l'invio è fallito
}

/*
 * RICEVE un messaggio
 */
int ricevi(int fd, char *buf, size_t dim) {
    size_t i = 0;
    char c;

    while (i + 1 < dim && recv(fd, &c, 1, 0) == 1) {
        if (c == '\n') {
            buf[i] = '\0';
            return 0; // Ricevuta una riga completa
        }
        buf[i++] = c;
    }
    return -1;
}
#endif
