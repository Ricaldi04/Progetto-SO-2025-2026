#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include "../generalHeaders/autenticazione.h"
#include "../Client/clientHeaders/rete.h"
#include "../generalHeaders/prenotazione.h"

#define SERVERPORT 8080

int setupconnectionServer(void);

int main(void){
    signal(SIGCHLD, SIG_IGN); // Processi figli terminati non restano zombie
    signal(SIGPIPE, SIG_IGN); /* Scrittura su connessione che non può ricevere
                                nel caso in cui il client fosse stato già chiuso
                                */

    int Server_fd = setupconnectionServer();
    struct sockaddr_in Client_address;
    int ClientFd;

    while(1){
        socklen_t Clientlen = sizeof(Client_address);
        ClientFd = accept( Server_fd, (struct sockaddr *) &Client_address, &Clientlen);
        if (ClientFd == -1){
            perror("Errore in accept :" );
            continue;
        }

        pid_t pid = fork();

        if(pid == -1){
            perror("Creazione del processo fallita");
            close(ClientFd);
        }
        else if (pid == 0){
            close(Server_fd); // Il figlio non accetta nuove connessioni
            printf("Un client si è connesso al socket %d\n", ClientFd);

            char richiesta[512];
            // Legge dal cliente finché resta collegato

            UTENTE sessione;
            int autenticato = 0;
            //Cosi abbiamo che il server abbia una sessione con i dati dell'utente
            //e un valore che permette di definire un autenticazione(che pero ancora non e utilizzato)
            memset(&sessione, 0, sizeof(sessione));


            while (ricevi(ClientFd, richiesta, sizeof(richiesta)) == 0) {
                char risposta[512] = "OK"; // Provvisoria per gli altri comandi

                if (strncmp(richiesta, "REG|", 4) == 0){
                    // autenticato diventa 1 solo se la registrazione riesce
                    if (registra_utente(richiesta, risposta, sizeof(risposta),&sessione) == 1)
                    autenticato = 1;
                }
                else if((strncmp(richiesta, "LOG|", 4) == 0)){
                    // se il login riesce, sessione contiene anche il ruolo dell'utente
                    if (gestione_login(richiesta, risposta, sizeof(risposta), &sessione) == 1)
                    autenticato = 1;
                }
                else
                    printf("Ricevuto: %s\n", richiesta);
                if (invia(ClientFd, risposta) == -1)
                    break;
            }
            close(ClientFd);
            exit(0);
        } else {
            close(ClientFd);
        }
    }
}

/*
 * Viene creato il socket e messo in ascolto
 */
int setupconnectionServer(void){
     int ServerFd;

    // Descrittore e indirizzo del server
    struct sockaddr_in Server_address ;

    // AF_INET = IPv4, SOCK_STREAM = TCP
    if ( (ServerFd = socket(AF_INET, SOCK_STREAM,0)) ==-1){
        perror("Errore creazione socket");
        exit(EXIT_FAILURE);
    }

    // Riavviare il server sulla stessa porta
    int si = 1;
    setsockopt(ServerFd, SOL_SOCKET, SO_REUSEADDR, &si, sizeof(si));
    memset(&Server_address, 0, sizeof(Server_address)); /* Scrive zero in tutti i byte della struct.
        Senza, i campi che non assegni conterrebbero valori casuali.
        Gli argomenti sono: dove scrivere, che valore, quanti byte.
        */

    Server_address.sin_family = AF_INET;
    Server_address.sin_addr.s_addr= htonl(INADDR_ANY);
    Server_address.sin_port= htons(SERVERPORT);

    if (bind( ServerFd, (struct sockaddr *) &Server_address, sizeof(Server_address)) == -1){
        perror("Errore della bind");
        exit(EXIT_FAILURE);
    }

    if (listen(ServerFd, 10) == -1){
        perror("Errore in listen");
        exit(EXIT_FAILURE);
    }

    printf("Server in ascolto sulla porta: %d\n", SERVERPORT);
    return ServerFd;
}
