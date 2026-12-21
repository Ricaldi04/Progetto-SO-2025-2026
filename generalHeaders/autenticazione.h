#ifndef AUTENTICAZIONE_H
#define AUTENTICAZIONE_H

#include <stddef.h>

/*
 * Gestisce la richiesta "REG|username|password|luogo|data"
 * e scrive in risposta "OK|id" oppure "ERR|motivo".
 */
void registra_utente(char *richiesta, char *risposta, size_t dim);
void controlla_login(char *richiesta, char *risposta, size_t dim);

#endif
