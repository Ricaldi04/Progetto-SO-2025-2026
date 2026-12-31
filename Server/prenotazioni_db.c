#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <unistd.h>
#include "./serverHeaders/prenotazioni_db.h"
#include "../Client/clientHeaders/rete.h"

#define MAX_PREN 512
#define FILE_TMP "Database/prenotazioni-db.tmp"

/* Converte "HH:MM" in minuti; -1 se formato non valido */
static int hhmm_min(const char *s) {
    int h, m, n = 0;
    if (!s || sscanf(s, "%2d:%2d%n", &h, &m, &n) != 2 || s[n] != '\0')
        return -1;
    if (h < 0 || h > 23 || m < 0 || m > 59)
        return -1;
    return h * 60 + m;
}

/* Vero se due prenotazioni hanno stessa data e intervalli [ini, fine) sovrapposti */
static int in_conflitto(const PRENOTAZIONE *a, const PRENOTAZIONE *b) {
    if (strcmp(a->data, b->data) != 0)
        return 0;
    int sa = hhmm_min(a->ora_inizio), ea = hhmm_min(a->ora_fine);
    int sb = hhmm_min(b->ora_inizio), eb = hhmm_min(b->ora_fine);
    return (sa >= 0 && ea > sa && sb >= 0 && eb > sb && sa < eb && sb < ea);
}

/* Parsing riga DB -> PRENOTAZIONE: id|data|ini|fine|richiedente|stato|nota */
static int riga_to_pren(const char *riga, PRENOTAZIONE *p) {
    int stato;
    memset(p, 0, sizeof(*p));
    if (sscanf(riga, "%u|%10[^|]|%5[^|]|%5[^|]|%49[^|]|%d|%255[^\n]",
               &p->id_prenotazione, p->data, p->ora_inizio, p->ora_fine,
               p->richiedente, &stato, p->nota) != 7)
        return -1;
    if (stato < STATO_ATTESA || stato > STATO_RIFIUTATA)
        return -1;
    p->stato = (STATO)stato;
    return 0;
}

/* Legge tutte le righe da uno stream già aperto (lock gestito dal chiamante) */
static int leggi_stream(FILE *f, PRENOTAZIONE *v, size_t max) {
    char riga[512];
    size_t n = 0;
    rewind(f);
    while (n < max && fgets(riga, sizeof(riga), f)) {
        if (riga[0] != '\n' && riga[0] != '\0' && riga_to_pren(riga, &v[n]) == 0)
            n++;
    }
    return (int)n;
}

int pren_carica_tutte(PRENOTAZIONE *lista, size_t max_elem) {
    FILE *f = fopen(FILE_PRENOTAZIONI, "r");
    if (!f)
        return 0; /* Archivio non ancora creato */
    if (flock(fileno(f), LOCK_SH) == -1) {
        fclose(f);
        return -1;
    }
    int n = leggi_stream(f, lista, max_elem);
    fclose(f); /* Rilascia LOCK_SH */
    return n;
}

/* Riscrive l'archivio tramite file temporaneo + rename (sotto LOCK_EX) */
static int salva_atomico(const PRENOTAZIONE *v, int n) {
    FILE *tmp = fopen(FILE_TMP, "w");
    if (!tmp)
        return -1;
    for (int i = 0; i < n; i++) {
        if (fprintf(tmp, "%u|%s|%s|%s|%s|%d|%s\n",
                    v[i].id_prenotazione, v[i].data, v[i].ora_inizio,
                    v[i].ora_fine, v[i].richiedente, (int)v[i].stato, v[i].nota) < 0) {
            fclose(tmp);
            unlink(FILE_TMP);
            return -1;
        }
    }
    if (fflush(tmp) == EOF || fclose(tmp) == EOF || rename(FILE_TMP, FILE_PRENOTAZIONI) == -1) {
        unlink(FILE_TMP);
        return -1;
    }
    return 0;
}

/* Aggiorna stato prenotazione; blocca l'approvazione se c'è conflitto con approvate */
static int aggiorna_stato(unsigned int id, STATO stato, char *resp, size_t dim) {
    FILE *f = fopen(FILE_PRENOTAZIONI, "a+");
    if (!f) {
        snprintf(resp, dim, "ERR|Errore archivio");
        return -1;
    }
    if (flock(fileno(f), LOCK_EX) == -1) {
        fclose(f);
        return -1;
    }

    PRENOTAZIONE v[MAX_PREN];
    int n = leggi_stream(f, v, MAX_PREN), idx = -1;
    for (int i = 0; i < n; i++) {
        if (v[i].id_prenotazione == id) { idx = i; break; }
    }
    if (idx == -1) {
        fclose(f);
        snprintf(resp, dim, "ERR|Non trovata");
        return 0;
    }

    if (stato == STATO_APPROVATA) {
        for (int i = 0; i < n; i++) {
            if (i != idx && v[i].stato == STATO_APPROVATA && in_conflitto(&v[idx], &v[i])) {
                fclose(f);
                snprintf(resp, dim, "ERR|Conflitto con prenotazione %u", v[i].id_prenotazione);
                return 0;
            }
        }
    }

    v[idx].stato = stato;
    int ok = salva_atomico(v, n);
    fclose(f); /* Rilascia LOCK_EX */

    if (ok == -1) {
        snprintf(resp, dim, "ERR|Salvataggio fallito");
        return -1;
    }
    snprintf(resp, dim, "OK|%s",
             stato == STATO_APPROVATA ? "Approvata" :
             stato == STATO_RIFIUTATA ? "Rifiutata" : "Stato aggiornato");
    return 0;
}

int gestione_admin_comando(const char *req, int fd, char *resp, size_t dim) {
    if (strcmp(req, "ADM_LIST") == 0) {
        PRENOTAZIONE v[MAX_PREN];
        int n = pren_carica_tutte(v, MAX_PREN);
        if (n < 0) { snprintf(resp, dim, "ERR|Lettura fallita"); return -1; }

        snprintf(resp, dim, "OK|%d", n);
        if (invia(fd, resp) == -1) return -1;
        for (int i = 0; i < n; i++) {
            char riga[512];
            snprintf(riga, sizeof(riga), "PREN|%u|%s|%s|%s|%s|%d|%s",
                     v[i].id_prenotazione, v[i].data, v[i].ora_inizio,
                     v[i].ora_fine, v[i].richiedente, (int)v[i].stato, v[i].nota);
            if (invia(fd, riga) == -1) return -1;
        }
        resp[0] = '\0'; /* Risposta già inviata su fd */
        return 0;
    }

    if (strcmp(req, "ADM_CONF") == 0) {
        PRENOTAZIONE v[MAX_PREN];
        int n = pren_carica_tutte(v, MAX_PREN);
        if (n < 0) { snprintf(resp, dim, "ERR|Lettura fallita"); return -1; }

        /* Raccoglie le coppie in conflitto in una singola scansione */
        int i1[MAX_PREN], i2[MAX_PREN], k = 0;
        for (int i = 0; i < n && k < MAX_PREN; i++) {
            for (int j = i + 1; j < n && k < MAX_PREN; j++) {
                if (in_conflitto(&v[i], &v[j])) { i1[k] = i; i2[k] = j; k++; }
            }
        }

        snprintf(resp, dim, "OK|%d", k);
        if (invia(fd, resp) == -1) return -1;
        for (int c = 0; c < k; c++) {
            char riga[512];
            PRENOTAZIONE *a = &v[i1[c]], *b = &v[i2[c]];
            snprintf(riga, sizeof(riga), "CONF|%u|%u|%s|%s-%s|%s-%s",
                     a->id_prenotazione, b->id_prenotazione, a->data,
                     a->ora_inizio, a->ora_fine, b->ora_inizio, b->ora_fine);
            if (invia(fd, riga) == -1) return -1;
        }
        resp[0] = '\0';
        return 0;
    }

    unsigned int id = 0;
    int stato = -1;
    if (sscanf(req, "ADM_APP|%u", &id) == 1)
        return aggiorna_stato(id, STATO_APPROVATA, resp, dim);
    if (sscanf(req, "ADM_RIF|%u", &id) == 1)
        return aggiorna_stato(id, STATO_RIFIUTATA, resp, dim);
    if (sscanf(req, "ADM_MOD|%u|%d", &id, &stato) == 2) {
        if (stato < STATO_ATTESA || stato > STATO_RIFIUTATA) {
            snprintf(resp, dim, "ERR|Stato non valido");
            return 0;
        }
        return aggiorna_stato(id, (STATO)stato, resp, dim);
    }

    snprintf(resp, dim, "ERR|Comando admin non valido");
    return 0;
}
