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

#define SERVERPORT 8080
#define SERVERADDRESS "127.0.0.1"

int setupConnection(void);

int main(void)
{
    signal(SIGPIPE, SIG_IGN);
    int fd = setupConnection();
    char risposta[512];
    int scelta;
    char comando[512];
    int autenticato = 0;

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
            memset(comando, 0, sizeof(comando));
            if (strncmp(risposta, "OK|", 3) == 0)
                {printf("Registrazione completata! Salve %s\n", risposta + 3);
                autenticato=1;}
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
            memset(comando, 0, sizeof(comando));
            if (strncmp(risposta, "OK|", 3) == 0){
                printf("Login eseguito con successo! (%s)\n", risposta + 3);
                autenticato = 1;
                //metodo di mostrare il menu delle operazioni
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
            printf("Carattere o numero non valido, riprova per favore\n");
            continue;
        }
    }
     
    while ((scelta = menu_op()) != 3) {
         switch(scelta) {
             case 1:
                    if(inse_prenotazione(fd, comando, sizeof(comando)) == -1){
                        printf("Errore nella richiesta di una nuova prenotazione \n");
                        printf("Torna nel menu delle operazioni");
                    }
                    // invia(fd, comando);
                 // comando = "NUova prenotazione";
                 break;
             case 2:
                 // comando = "Elencare le prenotaizoni";
                 break;
             default:
                 continue;
         }
    }
    /*     if (invia(fd, comando) == -1 ||
             ricevi(fd, risposta, sizeof(risposta)) == -1) {
                 puts("Connessione persa");
                 break;
             }
         printf("Risposta del server: %s\n", risposta);
        }
    
    */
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
