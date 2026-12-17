#ifndef RETE_H
#define RETE_H

#include <stddef.h>

// Invia una riga sul socket, aggiungendo '\n'.
// Restituisce 0 se va a buon fine, -1 in caso di errore.
int invia(int fd, const char *riga);

// Riceve una riga dal socket e la mette in buf, senza '\n'.
// Restituisce -1 se la connessione si chiude, in caso di errore
// o se la riga non sta in dim byte.
int ricevi(int fd, char *buf, size_t dim);

#endif
