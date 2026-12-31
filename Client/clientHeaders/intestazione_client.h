#ifndef Intestazioneclient_h
#define Intestazioneclient_h

#include <stddef.h>

int login(char *comando, size_t dim);
int menu_accesso(void);

/* Chiede i dati e prepara il comando REG. Restituisce -1 se l'input finisce */
int chiedi_registrazione(char *comando, size_t dim);

int menu_op(void);

int menu_admin(void); // menu riservato all'amministratore

/* Legge e valida l'ID di una prenotazione da stdin; restituisce 0 se ok, -1 su errore */
int chiedi_id_prenotazione(unsigned int *id);

/* Legge e valida il nuovo stato (0=attesa, 1=approvata, 2=rifiutata); 0 ok, -1 errore */
int chiedi_stato_prenotazione(int *stato);

#endif
