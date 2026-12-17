#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "./Headers/rete.h"
#include "./Headers/Intestazioneclient.h"

#define SERVERPORT 8080
#define SERVERADDRESS "127.0.0.1"

int setupConnection(void);

int main (void){
    int fd = setupConnection();
    char risposta[512];
    int id;
    
    


/*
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
             puts("Connesione persa");
             break;
         }
     printf("Risposta del server: %s\n", risposta);
    }

    close(fd);
    return 0;
    */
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
