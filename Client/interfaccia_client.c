#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./clientHeaders/intestazione_client.h"
#include "clientHeaders/rete.h"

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


static int leggi_numero(void) {
    char buf[16], *fine;
    if (leggi_riga(buf, sizeof(buf)) == -1)
        return -1;

    long n = strtol(buf, &fine, 10);
    if (fine == buf || *fine != '\0' || n <= 0 || n > 10)
        return 0;
    return (int)n;
}

static int leggi_scelta(void) {
    int n = leggi_numero();
    return n == -1 ? 3 : n;   // input finito: esci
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

int mostra_medici(int fd)
{
    char riga[512], nome[50], cognome[50], spec[50];
    int id;

    if (invia(fd, "MED|") == -1 || ricevi(fd, riga, sizeof(riga)) == -1)
        return -1;
    if (strncmp(riga, "ERR|", 4) == 0) {
        printf("Errore: %s\n", riga + 4);
        return 0;
    }

    printf("Medici disponibili: \n");
    while (ricevi(fd, riga, sizeof(riga)) == 0) {
        if (strcmp(riga, "FINE") == 0)
            return 0;
        if (sscanf(riga, "%d|%49[^|]|%49[^|]|%49[^\n]",
                   &id, nome, cognome, spec) == 4)
            printf("  %d) %s %s - %s\n", id, nome, cognome, spec);
    }
    return -1;
}

int inse_prenotazione(int fd, char *buf, int dim){

    int id;
    char data_prenotazione[11], ora_inizio[6], ora_fine[6];

    printf("--------------------RICHIESTA DI PRENOTAZIONE----------------------\n");
    printf("--------------------Scegli il medico che vuoi----------------------\n");
    if(mostra_medici(fd) == -1 ){
        printf("Errore nel mostrare i medici! ");
        return -1;
    }
    do{
        printf("Inserisci l'ID del medico che vuoi scegliere: \n");
        id = leggi_scelta();
        if(id == -1){
            return -1; 
        }
        if (id == 0){
            printf("Valore inserito non corretto \n");
        }
        
    }while(id == 0);

    printf("Perfetto! Adesso compila i dati della prenotazione.\n");

    while(1){
    if(chiedi_campo("Scrivi la data della prenotazione del medico (GG-MM-AAAA)", data_prenotazione, sizeof(data_prenotazione)) == -1){
        return -1;
    }
    if (data_valida(data_prenotazione)){
        break;
    }
    puts("Data non valida");
    }

    if(chiedi_campo("Scrivi l'ora di inizio prenotazione", ora_inizio, sizeof(ora_inizio)) == -1 ||
       chiedi_campo("Scrivi l'ora di fine prenotazione", ora_fine, sizeof(ora_fine)) == -1 ){
        return -1;
    }
    snprintf(buf, dim,"PRE|%s|%s|%s|%d", data_prenotazione, ora_inizio, ora_fine, id);
    return 0;
    //chiedi_campo("Scrivi l'ID del me", buffer, dim buffer);
    //mostra medici
}


