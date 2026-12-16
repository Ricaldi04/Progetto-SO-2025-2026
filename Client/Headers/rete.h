#ifndef RETE_H
#define RETE_H

#include <stddef.h>
// Invia un messaggio al server, aggiungendo \n
int invia(int fd, const char *riga);
//Riceve il messaggio dal server e lo mette in buf
int ricevi(int fd, char *buf, size_t dim);
#endif
