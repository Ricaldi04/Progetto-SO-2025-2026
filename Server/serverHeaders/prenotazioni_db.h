#ifndef PRENOTAZIONI_DB_H
#define PRENOTAZIONI_DB_H

#include <stddef.h>
#include "../../generalHeaders/prenotazione.h"

/* Percorso del file di persistenza delle prenotazioni */
#define FILE_PRENOTAZIONI "Database/prenotazioni-db"

/* Carica tutte le prenotazioni dal file con lock condiviso (LOCK_SH) */
int pren_carica_tutte(PRENOTAZIONE *lista, size_t max_elem);

/* Gestisce un comando amministrativo (ADM_LIST, ADM_APP, ADM_RIF, ADM_MOD, ADM_CONF) */
int gestione_admin_comando(const char *req, int fd, char *resp, size_t dim);

#endif
