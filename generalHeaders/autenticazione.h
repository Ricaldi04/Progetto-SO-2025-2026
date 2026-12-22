#ifndef AUTENTICAZIONE_H
#define AUTENTICAZIONE_H
#include "prenotazione.h"

#include <stddef.h>

typedef enum {
    DB_OK         =  0,
    DB_NON_TROVATO = -1, // utent non trovato nel DB
    DB_DUPLICATO  = -2, // utente gia presente 
    DB_PIENO      = -3, // Numero di id gia pieni
    DB_ERRORE     = -4 // errore nel collegamento del DB
} EsitoDb;

typedef enum {
    LOGIN_OK = 0,
    LOGIN_CREDENZIALI_ERRATE =-1
} EsitoLogin;

/*
 * Gestisce la richiesta "REG|username|password|luogo|data"
 * e scrive in risposta "OK|id" oppure "ERR|motivo".
 */

int controlla_login(const char *username, const char *password, UTENTE *u);
int registra_utente(char *richiesta, char *risposta, size_t dim, UTENTE *sessione);
int gestione_login( char *richiesta,  char *risposta, int dim, UTENTE *sessione);

#endif
