#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include "./Header/Intestazioneclient.h"

#define SERVERPORT 8080
#define SERVERADDRESS "127.0.0.1"

int setupConnection(void);

int main (void){
    int Client_socket_fd = setupConnection();
    int scelta = menu();   
    printf("%d\n", scelta);
    close(Client_socket_fd);
    printf("finito");
    return(0);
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