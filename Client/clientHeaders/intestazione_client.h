#ifndef Intestazioneclient_h
#define Intestazioneclient_h

#include <stddef.h>

int login(char *comando, size_t dim);
int menu_accesso(void);
/* Chiede i dati e prepara il comando REG. Restituisce -1 se l'input finisce */
int chiedi_registrazione(char *comando, size_t dim);
int menu_op(void);
int menu_admin(void); // menu riservato all'amministratore

#endif
