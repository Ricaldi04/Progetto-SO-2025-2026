#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include "../Headers/booking.h"

#define SERVERPORT 8080

int setupconnectionServer(void);


int main(void){
    
    int Server_fd = setupconnectionServer();

    struct sockaddr_in Client_address;
    int ClientFd;
    socklen_t Clientlen = sizeof(Client_address);
    

    while(1){
        printf("Server attivo chiunque puo farsi avanti\n");
        ClientFd = accept( Server_fd, (struct sockaddr *) &Client_address, &Clientlen); // Inserire dati client
       
        if (ClientFd == -1){
        perror("errore accept :" );
        exit(-1);
        }
        
        printf("-----------------------------------------------------------------\n");
        printf("---------------------------DASHBOARD------------------------------\n");
        printf("---------------Scegli il comando da voler eseguire --------------\n");
        printf("1-Registra la prenotazione");
        
        }
        close(Server_fd);
        
}

int setupconnectionServer(){
     int ServerFd; 
    // definizione dei descrittori del server e del client

    struct sockaddr_in Server_address ;

    if ( (ServerFd = socket(AF_INET, SOCK_STREAM,0)) ==-1){
        perror("Errore creazione socket: ");
        exit(1);
    }
    Server_address.sin_family = AF_INET;
    Server_address.sin_addr.s_addr= INADDR_ANY;
    Server_address.sin_port= htons(SERVERPORT);

    if (bind( ServerFd, (struct sockaddr *) &Server_address, sizeof(Server_address)) == -1){
        perror("Errore della bind: ");
        exit(-1);
    }
    if (listen(ServerFd, 10) == -1){
        perror("Errore in listen: ");
        exit(-1);
    }
    
    printf("Completamente della socket server \n");

    return ServerFd;
}

