#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>
#include "./clientHeaders/rete.h"
#include "./clientHeaders/intestazione_client.h"
#include "../generalHeaders/prenotazione.h" // per RUOLO_ADMIN

#define SERVERPORT 8080
#define SERVERADDRESS "127.0.0.1"

int setupConnection(void);

/* Legge n righe successive dal socket e le stampa a schermo */
static void stampa_righe_risposta(int sock_fd, int n, const char *prefisso_atteso) {
    char riga[512];
    for (int i = 0; i < n; i++) {
        if (ricevi(sock_fd, riga, sizeof(riga)) == -1) {
            printf("Errore ricezione dati dal server.\n");
            return;
        }
        /* Stampa la riga anche se il prefisso non combacia, così non si perde l'avviso */
        if (prefisso_atteso == NULL || strncmp(riga, prefisso_atteso, strlen(prefisso_atteso)) == 0)
            printf("%s\n", riga);
        else
            printf("Risposta inattesa: %s\n", riga);
    }
}

/* Gestisce le operazioni del menu amministratore (voci 1..5) */
static void esegui_comando_admin(int sock_fd, int scelta) {
    char cmd[128];
    char resp[512];
    unsigned int id = 0;
    int stato = 0;

    switch (scelta) {
        case 1: /* Visualizza tutte le prenotazioni */
            snprintf(cmd, sizeof(cmd), "ADM_LIST");
            break;

        case 2: /* Approva prenotazione */
            if (chiedi_id_prenotazione(&id) != 0)
                return;
            snprintf(cmd, sizeof(cmd), "ADM_APP|%u", id);
            break;

        case 3: /* Rifiuta prenotazione */
            if (chiedi_id_prenotazione(&id) != 0)
                return;
            snprintf(cmd, sizeof(cmd), "ADM_RIF|%u", id);
            break;

        case 4: /* Modifica stato prenotazione */
            if (chiedi_id_prenotazione(&id) != 0 || chiedi_stato_prenotazione(&stato) != 0)
                return;
            snprintf(cmd, sizeof(cmd), "ADM_MOD|%u|%d", id, stato);
            break;

        case 5: /* Verifica conflitti */
            snprintf(cmd, sizeof(cmd), "ADM_CONF");
            break;

        default:
            puts("Scelta non valida");
            return;
    }

    if (invia(sock_fd, cmd) == -1 || ricevi(sock_fd, resp, sizeof(resp)) == -1) {
        printf("Errore di comunicazione con il server.\n");
        return;
    }

    printf("%s\n", resp);

    /* Per ADM_LIST e ADM_CONF il server invia OK|<n> seguito da n righe */
    int n = 0;
    if ((scelta == 1 || scelta == 5) && sscanf(resp, "OK|%d", &n) == 1 && n > 0) {
        const char *pref = (scelta == 1) ? "PREN|" : "CONF|";
        stampa_righe_risposta(sock_fd, n, pref);
    }
}

int main(void)
{
    signal(SIGPIPE, SIG_IGN);
    int fd = setupConnection();
    char risposta[512];
    int scelta;
    char comando[512];
    int autenticato = 0;
    int ruolo = RUOLO_USER_STANDARD; // chi si registra è sempre utente standard

    /* Menu di accesso: 2 passa alla dashboard, 3 esce */
    while (!autenticato)
    {
        scelta = menu_accesso();
        switch (scelta)
        {
        case 1:
            if (chiedi_registrazione(comando, sizeof(comando)) == -1)
                break;

            if (invia(fd, comando) == -1 ||
                ricevi(fd, risposta, sizeof(risposta)) == -1)
            {
                puts("Connessione persa");
                close(fd);
                return 1;
            }
            if (strncmp(risposta, "OK|", 3) == 0) {
                printf("Registrazione completata! Salve %s\n", risposta + 3);
                autenticato = 1;
            }
            else if (strncmp(risposta, "ERR|", 4) == 0)
                printf("Registrazione fallita: %s\n", risposta + 4);
            else
                printf("Risposta inattesa: %s\n", risposta);
            break;

        case 2:
            if ((login(comando, sizeof(comando)) == -1))
            {
                printf("Errore nel login, ritorna al menu principale \n");
                break;
            }
            if (invia(fd, comando) == -1 || ricevi(fd, risposta, sizeof(risposta)) == -1)
            {
                puts("Connessione persa");
                close(fd);
                return 1;
            }
            if (strncmp(risposta, "OK|", 3) == 0) {
                printf("Login eseguito con successo! (%s)\n", risposta + 3);
                // risposta = OK|id|username|ruolo : %* salta i campi che non servono
                sscanf(risposta, "OK|%*d|%*[^|]|%d", &ruolo);
                autenticato = 1;
            }
            else if (strncmp(risposta, "ERR|", 4) == 0)
                printf("Login : %s\n", risposta + 4);
            else
                printf("Risposta inattesa: %s\n", risposta);
            break;
        case 3:
            close(fd);
            exit(0);
        default:
            printf("Carattere non valido, riprova per favore\n");
            continue;
        }
    }

    if (ruolo == RUOLO_ADMIN) {
        while ((scelta = menu_admin()) != 6) {
            esegui_comando_admin(fd, scelta);
        }
    } else {
        while ((scelta = menu_op()) != 3) {
            switch (scelta) {
            case 1:
                // nuova prenotazione
                break;
            case 2:
                // elenco prenotazioni
                break;
            default:
                continue;
            }
        }
    }
    close(fd);
    return 0;
}

int setupConnection()
{
    int ClientSocket;
    struct sockaddr_in ServerAddress;

    if ((ClientSocket = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("Errore di creazione socket ");
        exit(EXIT_FAILURE);
    }
    memset(&ServerAddress, 0, sizeof(ServerAddress));
    // facendo cosi si azzera tutti i campi della struttura, per non avere problemi su altri so

    ServerAddress.sin_family = AF_INET;
    ServerAddress.sin_port = htons(SERVERPORT);
    ServerAddress.sin_addr.s_addr = inet_addr(SERVERADDRESS);

    if ((connect(ClientSocket, (struct sockaddr *)&ServerAddress, sizeof(ServerAddress))) == -1)
    {
        perror("Connessione non stabilita ");
        close(ClientSocket); // si deve chiudere comunque la socket, cosi che non rimanga aperta
        exit(EXIT_FAILURE);
    }

    printf(" Utente connesso al server: %s \n", SERVERADDRESS);
    return ClientSocket;
}
