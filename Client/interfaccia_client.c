#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./clientHeaders/intestazione_client.h"
#include "../generalHeaders/prenotazione.h"

/*
 * Legge una riga da stdin rimuovendo il '\n' finale.
 * Se l'input eccede la dimensione del buffer, svuota il resto della riga e
 * azzera buf per forzare una nuova richiesta a monte.
 * Restituisce -1 su EOF/errore di lettura, 0 altrimenti.
 */
static int leggi_riga(char *buf, size_t dim) {
    fflush(stdout);
    if (fgets(buf, (int)dim, stdin) == NULL)
        return -1;

    size_t n = strcspn(buf, "\n");
    if (buf[n] == '\n') {
        buf[n] = '\0';
    } else {
        int c;
        int extra = 0;

        /* Scarta i caratteri residui fino a fine riga o EOF */
        while ((c = getchar()) != '\n' && c != EOF)
            extra = 1;

        if (extra)
            buf[0] = '\0';
    }
    return 0;
}

/*
 * Chiede un campo testuale finché non è non vuoto, rientra in dim e non
 * contiene il separatore di protocollo '|'.
 */
static int chiedi_campo(const char *domanda, char *buf, size_t dim) {
    while (1) {
        printf("%s: ", domanda);
        if (leggi_riga(buf, dim) == -1)
            return -1;

        if (buf[0] != '\0' && strchr(buf, '|') == NULL)
            return 0;

        puts("Valore non valido (vuoto, troppo lungo o contiene '|')");
    }
}

/*
 * Verifica che la stringa rispetti il formato GG-MM-AAAA (lunghezza 10)
 * e rappresenti una data di calendario valida, includendo gli anni bisestili.
 */
static int data_valida(const char *s) {
    int g, m, a;
    int letti = 0;

    if (s == NULL || strlen(s) != 10)
        return 0;

    if (sscanf(s, "%2d-%2d-%4d%n", &g, &m, &a, &letti) != 3 || letti != 10)
        return 0;

    if (a < 1900 || m < 1 || m > 12 || g < 1)
        return 0;

    int giorni[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0)
        giorni[1] = 29;

    return g <= giorni[m - 1];
}

/* Costruisce il comando di registrazione formattato per il protocollo TCP */
int chiedi_registrazione(char *comando, size_t dim) {
    char username[50], password[50], luogo[50], data[16];

    puts("----------REGISTRAZIONE----------");
    if (chiedi_campo("Nome utente", username, sizeof(username)) == -1 ||
        chiedi_campo("Password", password, sizeof(password)) == -1 ||
        chiedi_campo("Luogo di nascita", luogo, sizeof(luogo)) == -1)
        return -1;

    while (1) {
        if (chiedi_campo("Data di nascita (GG-MM-AAAA)", data, sizeof(data)) == -1)
            return -1;
        if (data_valida(data))
            break;
        puts("Data non valida");
    }

    snprintf(comando, dim, "REG|%s|%s|%s|%s", username, password, luogo, data);
    return 0;
}

/* Legge una scelta numerica dal menu; su EOF restituisce 3 (uscita) */
static int leggi_scelta(void) {
    char buf[16];
    if (leggi_riga(buf, sizeof(buf)) == -1)
        return 3;
    return atoi(buf);
}

/* Menu iniziale di accesso */
int menu_accesso(void) {
    printf("-------------ACCESSO-------------\n");
    printf("1-Registrati\n");
    printf("2-Login\n");
    printf("3-Esci\n");
    printf("Fai la tua scelta\n");
    return leggi_scelta();
}

/* Raccoglie le credenziali e prepara il comando LOG|<user>|<pass> */
int login(char *buf, size_t dim) {
    char username[50], password[50];

    printf("---------------------------LOGIN-----------------------------\n");
    printf("---------------Inserisci i dati per il login-----------------\n");
    if (chiedi_campo("Username", username, sizeof(username)) == -1 ||
        chiedi_campo("Password", password, sizeof(password)) == -1) {
        return -1;
    }

    snprintf(buf, dim, "LOG|%s|%s", username, password);
    return 0;
}

/* Menu riservato all'utente standard */
int menu_op(void) {
    printf("---------------------------BENTORNATO-----------------------------\n");
    printf("-----------------Scegli l'operazione che vuoi fare-----------------\n");
    printf("1-Inserisci una nuova prenotazione\n");
    printf("2-Visualizza le tue prenotazioni\n");
    printf("3-Esci\n");
    printf("Fai la tua scelta\n");
    return leggi_scelta();
}

/* Menu riservato all'amministratore (opzioni 1..5 mappate su ADM_*) */
int menu_admin(void) {
    int scelta;

    printf("-------------AMMINISTRATORE-------------\n");
    printf("1-Visualizza tutte le prenotazioni\n");
    printf("2-Approva una richiesta\n");
    printf("3-Rifiuta una richiesta\n");
    printf("4-Modifica lo stato di una prenotazione\n");
    printf("5-Controlla i conflitti\n");
    printf("6-Esci\n");
    printf("Fai la tua scelta\n");

    scelta = leggi_scelta();
    /* Su EOF leggi_scelta() ritorna 3: in admin l'uscita è 6 */
    if (feof(stdin))
        return 6;

    return scelta;
}

/* Legge e valida un ID numerico (> 0) di prenotazione da stdin */
int chiedi_id_prenotazione(unsigned int *id) {
    char buf[64];
    unsigned int valore = 0;
    char extra;

    if (id == NULL)
        return -1;

    printf("ID prenotazione: ");
    if (fgets(buf, sizeof(buf), stdin) == NULL)
        return -1;

    /* Rifiuta valori nulli, negativi o caratteri residui dopo il numero */
    if (sscanf(buf, " %u %c", &valore, &extra) != 1 || valore == 0) {
        printf("ID non valido.\n");
        return -1;
    }

    *id = valore;
    return 0;
}

/* Legge e valida il nuovo stato: 0=Attesa, 1=Approvata, 2=Rifiutata */
int chiedi_stato_prenotazione(int *stato) {
    char buf[64];
    int valore = -1;
    char extra;

    if (stato == NULL)
        return -1;

    printf("Nuovo stato (0=Attesa, 1=Approvata, 2=Rifiutata): ");
    if (fgets(buf, sizeof(buf), stdin) == NULL)
        return -1;

    if (sscanf(buf, " %d %c", &valore, &extra) != 1 ||
        valore < STATO_ATTESA || valore > STATO_RIFIUTATA) {
        printf("Stato non valido.\n");
        return -1;
    }

    *stato = valore;
    return 0;
}
