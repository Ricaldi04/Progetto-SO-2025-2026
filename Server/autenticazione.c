#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/file.h>
#include "../generalHeaders/prenotazione.h"

#define FILE_UTENTI "Database/credenziali-db"
#define ID_MIN 1000
#define ID_MAX 9999

static int riga_a_utente(const char *riga, UTENTE *u){
    int id,ruolo;
    char username[MAX_STR], password[MAX_STR], luogo[MAX_STR], data_di_nascita[MAX_STR];
    if( sscanf(riga,"%d|%49[^|]|%49[^|]|%49[^|]|%49[^|]|%d",&id, username, password, luogo, data_di_nascita, ruolo) == -1){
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













// Un campo è valido se non è vuoto
static int campo_valido(const char *s, size_t max) {
    return s != NULL && s[0] !='\0' && strlen(s) < max;
}

void registra_utente(char *richiesta, char *risposta, size_t dim) {
    UTENTE u = {0};

    strtok(richiesta, "|"); // salta "REG"
    char *username = strtok(NULL, "|");
    char *password = strtok(NULL, "|");
    char *luogo    = strtok(NULL, "|");
    char *data     = strtok(NULL, "|");

    if (!campo_valido(username, sizeof(u.username)) ||
        !campo_valido(password, sizeof(u.password)) ||
        !campo_valido(luogo, sizeof(u.luogo_nascita)) ||
        !campo_valido(data, sizeof(u.data_nascita))) {
        snprintf(risposta, dim, "ERR|Dati mancanti o troppo lunghi");
        return;
    }

    FILE *f = fopen(FILE_UTENTI, "a+"); // crea il file se non esiste
    if (f == NULL) {
        perror("Apertura file utenti");
        snprintf(risposta, dim, "ERR|Errore nell' apertura del file");
        return;
    }

    /* Lock: due processi figli non devono registrare nello stesso momento,
       altrimenti potrebbero assegnare lo stesso ID */
    if (flock(fileno(f), LOCK_EX) == -1) {
        perror("flock");
        fclose(f);
        snprintf(risposta, dim, "ERR|Errore del server");
        return;
    }

    /* Formato di ogni riga: id|username|password|luogo|data|ruolo */
    rewind(f);
    char riga[256];
    int ultimo_id = ID_MIN - 1;

    while (fgets(riga, sizeof(riga), f) != NULL) {
        int id;
        char nome[MAX_STR];
        if (sscanf(riga, "%d|%49[^|]", &id, nome) != 2)
            continue;
        if (strcmp(nome, username) == 0) {
            snprintf(risposta, dim, "ERR|Nome utente già in uso");
            fclose(f); // chiude e rilascia il lock
            return;
        }
        if (id > ultimo_id)
            ultimo_id = id;
    }

    if (ultimo_id >= ID_MAX) {
        snprintf(risposta, dim, "ERR|ID esauriti");
        fclose(f);
        return;
    }

    u.id = ultimo_id + 1;
    u.ruolo = RUOLO_USER_STANDARD; // il ruolo lo decide il server
    strcpy(u.username, username);
    strcpy(u.password, password);
    strcpy(u.luogo_nascita, luogo);
    strcpy(u.data_nascita, data);

    fseek(f, 0, SEEK_END);
    int scritto = fprintf(f, "%d|%s|%s|%s|%s|%d\n", u.id, u.username,
                          u.password, u.luogo_nascita, u.data_nascita, u.ruolo);

    if (scritto < 0 || fflush(f) == EOF)
        snprintf(risposta, dim, "ERR|Salvataggio fallito");
    else
        snprintf(risposta, dim, "OK|%d", u.id);

    fclose(f);
}

void controlla_login(char *richiesta, char *risposta, size_t dim){
    strtok(richiesta, "|"); // salta "LOG"
    char *username = strtok(NULL, "|");
    char *password = strtok(NULL, "|");
     if (!campo_valido(username, MAX_STR) ||
        !campo_valido(password, MAX_STR)){
        snprintf(risposta, dim, "ERR|Dati mancanti o troppo lunghi");
        return;
        }
    FILE *f = fopen(FILE_UTENTI, "a+"); // crea il file se non esiste
    if (f == NULL) {
        perror("Apertura file utenti");
        snprintf(risposta, dim, "ERR|Errore nell' apertura del file");
        return;
    }
    if (flock(fileno(f), LOCK_SH) == -1) {
        perror("flock");
        fclose(f);
        snprintf(risposta, dim, "ERR|Errore del server");
        return;
    }
    rewind(f);
    char riga[256];
    int id;
    char check1[MAX_STR];
    char check2[MAX_STR];
    while (fgets(riga, sizeof(riga), f) != NULL){
        if(sscanf(riga, "%d|%49[^|]|%49[^|]", &id, check1, check2) != 3)
        continue;
        if(strcmp(username,check1)){
            if(strcmp(password, check2) == 0)
                snprintf(risposta,dim, "OK|%d|%s", id,check1);
            else
                snprintf(risposta, dim, "ERR|Credenziali errate");
                fclose(f);
                return;    
        }
     snprintf(risposta,dim,"ERR|Credenziali errate!");
     fclose(f);
     return;

}
