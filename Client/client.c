#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "./clientHeaders/rete.h"
#include "./clientHeaders/intestazione_client.h"

#define SERVERPORT 8080
#define SERVERADDRESS "127.0.0.1"

int setupConnection(void);

int main (void){
    int fd = setupConnection();
    char risposta[512];
    int scelta;

    /* Menu di accesso: 2 passa alla dashboard, 3 esce */
    while ((scelta = menu_accesso()) != 2) {
        if (scelta == 3) {
            close(fd);
            return 0;
        }
        if (scelta != 1)
            continue;

        char comando[512];
        if (chiedi_registrazione(comando, sizeof(comando)) == -1)
            continue;

        if (invia(fd, comando) == -1 ||
            ricevi(fd, risposta, sizeof(risposta)) == -1) {
            puts("Connessione persa");
            close(fd);
            return 1;
        }

        if (strncmp(risposta, "OK|", 3) == 0)
            printf("Registrazione completata! Il tuo ID è %s\n", risposta + 3);
        else if (strncmp(risposta, "ERR|", 4) == 0)
            printf("Registrazione fallita: %s\n", risposta + 4);
        else
            printf("Risposta inattesa: %s\n", risposta);
    }

    while ((scelta = menu()) != 3) {
     const char *comando;

     switch(scelta) {
         case 1:
             comando = "NEW";
             break;
         case 2:
             comando = "LIST";
             break;
         default:
             continue;
     }

     if (invia(fd, comando) == -1 ||
         ricevi(fd, risposta, sizeof(risposta)) == -1) {
             puts("Connessione persa");
             break;
         }
     printf("Risposta del server: %s\n", risposta);
    }

    close(fd);
    return 0;
}

int setupConnection(){
int ClientSocket;
struct sockaddr_in ServerAddress;

if ((ClientSocket = socket(AF_INET, SOCK_STREAM, 0)) == -1 ){
    perror("Errore di creazione socket: ");
    exit(-1);
}

ServerAddress.sin_family = AF_INET;
ServerAddress.sin_port = htons(SERVERPORT);
ServerAddress.sin_addr.s_addr = inet_addr(SERVERADDRESS);

if( (connect(ClientSocket,(struct sockaddr *) &ServerAddress, sizeof(ServerAddress)))== -1){
    perror("Connessione non stabilita: ");
    exit(-1);
}

printf (" Utente connesso al server: %s \n", SERVERADDRESS);
return ClientSocket;
}
