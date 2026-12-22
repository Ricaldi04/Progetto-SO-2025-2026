#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/file.h>
#include "../generalHeaders/prenotazione.h"
#include "../generalHeaders/autenticazione.h"
#define FILE_UTENTI "Database/credenziali-db"
#define ID_MIN 1000
#define ID_MAX 9999


//Permette di poter scrivere i dati di un utente all-interno di una struttura dl tipo UTENTE 

static int riga_a_utente(const char *riga, UTENTE *u){
    int id,ruolo;
    char username[MAX_STR], password[MAX_STR], luogo[MAX_STR], data_di_nascita[11];
    if( sscanf(riga,"%d|%49[^|]|%49[^|]|%49[^|]|%49[^|]|%d",&id, username, password, luogo, data_di_nascita, &ruolo) == -6){
        return -1;
    }
    memset(u,0,sizeof(*u));
    u->id = id;
    u->ruolo = ruolo;
    snprintf(u->username, sizeof(u->username), "%s", username);
    snprintf(u->password, sizeof(u->password), "%s", password);
    snprintf(u->luogo_nascita, sizeof(u->luogo_nascita), "%s", luogo);
    snprintf(u->data_nascita, sizeof(u->data_nascita), "%s", data_di_nascita);
    return 0;
}

//Permette la ricerca dell utente all' interno del file e di salvare su u, le invio se si trova username
static int db_cerca_utente(const char *username, UTENTE *out){
    FILE *f = fopen(FILE_UTENTI, "r");
    if (f == NULL) {
         perror("Apertura file utenti");
        return DB_NON_TROVATO;
    }

    if (flock(fileno(f), LOCK_SH) == -1) {
        perror("flock");
        fclose(f);
        return DB_ERRORE;
    }

    char riga[512];
    UTENTE u;
    while (fgets(riga, sizeof(riga), f) != NULL) {
        if (riga_a_utente(riga, &u) == -1)
            continue;
        if (strcmp(u.username, username) == 0) {
            *out = u;
            fclose(f);               /* chiude e rilascia il lock */
            return DB_OK;
        }
    }
    fclose(f);
    return DB_NON_TROVATO;


}

//Permette di inserire dentro il DB l'utente
static int db_salva_utente(UTENTE *u){
FILE *f = fopen(FILE_UTENTI, "a+");   /* crea il file se non esiste */
    if (f == NULL) {
        perror("Apertura file utenti");
        return DB_NON_TROVATO;
    }

    if (flock(fileno(f), LOCK_EX) == -1) {
        perror("flock");
        fclose(f);
        return DB_ERRORE;
    }

    rewind(f);
    char riga[512];
    int ultimo_id = ID_MIN - 1;
    UTENTE esistente;

    while (fgets(riga, sizeof(riga), f) != NULL) {
        if (riga_a_utente(riga, &esistente) == -1)
            continue;
        if (strcmp(esistente.username, u->username) == 0) {
            fclose(f);
            return DB_DUPLICATO;
        }
        if (esistente.id > ultimo_id)
            ultimo_id = esistente.id;
    }

    if (ultimo_id >= ID_MAX) {
        fclose(f);
        return DB_PIENO;
    }

    u->id = ultimo_id + 1;

    fseek(f, 0, SEEK_END);   /* tra lettura e scrittura serve riposizionarsi */
    int scritto = fprintf(f, "%d|%s|%s|%s|%s|%d\n", u->id, u->username,
                          u->password, u->luogo_nascita, u->data_nascita, u->ruolo);

    if (scritto < 0 || fflush(f) == EOF) {
        fclose(f);
        return DB_ERRORE;
    }

    fclose(f);
    return DB_OK;
}


int controlla_login(const char *username, const char *password, UTENTE *u){
    UTENTE trovato;
    switch (db_cerca_utente(username, &trovato))
    {
    case DB_OK:
            break;
    case DB_NON_TROVATO:
        return LOGIN_CREDENZIALI_ERRATE; // vuol dire che non si e trovato l'utente
    default:
        return -1;

    }
    if(strcmp(password, trovato.password) != 0){
        return LOGIN_CREDENZIALI_ERRATE;
    }
    *u = trovato;
    return 0;


}
// Un campo è valido se non è vuoto
static int campo_valido(const char *s, size_t max) {
    return s != NULL && s[0] !='\0' && strlen(s) < max;
}

int registra_utente(char *richiesta, char *risposta, size_t dim, UTENTE *sessione) {
    UTENTE u = {0};

    strtok(richiesta, "|"); // salta "REG"
    char *username = strtok(NULL, "|");
    char *password = strtok(NULL, "|");
    char *luogo    = strtok(NULL, "|");
    char *data_nascita     = strtok(NULL, "|");

    if (!campo_valido(username, sizeof(u.username)) ||
        !campo_valido(password, sizeof(u.password)) ||
        !campo_valido(luogo, sizeof(u.luogo_nascita)) ||
        !campo_valido(data_nascita, sizeof(u.data_nascita))) {
        snprintf(risposta, dim, "ERR|Dati mancanti o troppo lunghi");
        return -1;
    }

    snprintf(u.username, sizeof(u.username), "%s", username);
    snprintf(u.password, sizeof(u.password), "%s", password);
    snprintf(u.luogo_nascita, sizeof(u.luogo_nascita), "%s", luogo);
    snprintf(u.data_nascita, sizeof(u.data_nascita), "%s", data_nascita);
    u.ruolo = 0;

    switch (db_salva_utente(&u))
    {
    case DB_OK:
        snprintf(risposta, dim, "OK|%s", u.username);
        *sessione = u;
        return 1;
    case DB_DUPLICATO:
        snprintf(risposta, dim, "ERR| Nome utente gia in uso! ");
        break;
    case DB_PIENO:
        snprintf(risposta, dim, "ERR| Non piu id disponibili");
        break;
    default:
        snprintf(risposta, dim, "ERR| Errore nel server");
        break;
    }
    return 0;

}

int gestione_login(char *richiesta, char *risposta, int dim, UTENTE *sessione){
    UTENTE u={0};
    strtok(richiesta, "|");
    char *username = strtok(NULL, "|");
    char *password = strtok(NULL, "|");

    if (!campo_valido(username, sizeof(u.username)) ||
        !campo_valido(password, sizeof(u.password))) {
        snprintf(risposta, dim, "ERR|Dati mancanti o troppo lunghi");
        return 0;
    }

    switch (controlla_login(username, password, &u))
    {
    case LOGIN_OK:
        snprintf(risposta, dim, "OK|%d|%s|%d", u.id, u.username, u.ruolo);
        *sessione = u;
        return 1;
    case LOGIN_CREDENZIALI_ERRATE:
        snprintf(risposta, dim, "ERR| Credenziali errate");
        break;
    }
    return 0;
    
}


