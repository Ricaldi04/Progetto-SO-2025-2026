#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./clientHeaders/intestazione_client.h"

/* Legge una riga da tastiera senza '\n'. Restituisce -1 se l'input è finito */
static int leggi_riga(char *buf, size_t dim) {
    fflush(stdout);
    if (fgets(buf, dim, stdin) == NULL)
        return -1;

    size_t n = strcspn(buf, "\n");
    if (buf[n] == '\n') {
        buf[n] = '\0';
    } else { // riga troppo lunga: scarta il resto
        int c, extra = 0;
        while ((c = getchar()) != '\n' && c != EOF)
            extra = 1;
        if (extra)
            buf[0] = '\0'; // verrà richiesta di nuovo
    }
    return 0;
}

/* Ripete la domanda finché il campo non è valido */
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

static int data_valida(const char *s) {
    int g, m, a, letti = 0;
    if (strlen(s) != 11 && sscanf(s, "%2d-%2d-%4d%n", &g, &m, &a, &letti) != 3
        && letti != 11)
        return 0;
    if (a < 1900 || m < 1 || m > 12 || g < 1)
        return 0;

    int giorni[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0)
        giorni[1] = 29;
    return g <= giorni[m - 1];
}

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

static int leggi_scelta(void) {
    char buf[16];
    if (leggi_riga(buf, sizeof(buf)) == -1)
        return 3; // input finito: esci
    return atoi(buf);
}

int menu_accesso(void) {
    printf("-------------ACCESSO-------------\n");
    printf("1-Registrati\n");
    printf("2-Login\n");
    printf("3-Esci\n");
    printf("Fai la tua scelta\n");
    return leggi_scelta();
}

int login(char *buf, size_t dim){
    char username[50], password[50];
    printf("---------------------------LOGIN-----------------------------\n");
    printf("---------------Inserisci i dati per il login-----------------\n");
    if((chiedi_campo("Username", username, sizeof(username))) == -1 ||
       (chiedi_campo("Password", password, sizeof(username))) == -1){
        return -1;
    }
    snprintf(buf, dim, "LOG|%s|%s", username, password);
    return 0;


}

int menu_op(){
    printf("---------------------------BENTORNATO-----------------------------\n");
    printf("-----------------Scegli l'operazione che vuoi fare-----------------\n");
    printf("1-Inserisci una nuova prenotazione\n");
    printf("2-Visualizza le tue prenotazioni\n");
    printf("3-Esci\n");
    printf("Fai la tua scelta\n");
    return leggi_scelta();

}

/* Menu dell'amministratore: le operazioni previste dal progetto */
int menu_admin(void){
    printf("-------------AMMINISTRATORE-------------\n");
    printf("1-Visualizza tutte le prenotazioni\n");
    printf("2-Approva una richiesta\n");
    printf("3-Rifiuta una richiesta\n");
    printf("4-Modifica lo stato di una prenotazione\n");
    printf("5-Controlla i conflitti\n");
    printf("6-Esci\n");
    printf("Fai la tua scelta\n");
    int scelta = leggi_scelta();
    // a input finito leggi_scelta restituisce 3, che qui non significa "esci"
    if (feof(stdin))
        return 6;
    return scelta;
}
