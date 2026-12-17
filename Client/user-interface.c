#include <stdio.h>
#include <string.h>
#include "../Headers/booking.h"

int inizio(int fd){
    int scelta;
    printf("---------------------------DASHBOARD------------------------------------\n");
    printf("---------------Benvenuto nel server per la gestione delle prenotazioni--\n");
    printf("1-Registrazione utente\n");
    printf("2-login\n");
    printf("3-Esci\n");
    printf("Fai la tua scelta\n");
    fflush(stdout);
    scanf("%d",&scelta);
    if(scelta == 1){
        printf("---------------------------Fase di registrazione---------------------\n");
        printf("--------------------Inserisci i dati per la registrazione------------\n");
        printf("Nome:\n");
        

    }else if (scelta == 2){
        printf("---------------------------Fase di login------------------------------\n");
        printf("--------------------Inserisci i dati per il login---------------------\n");
        printf("username:\n");

    }
    else if(scelta == 3){
        printf("---------------------------Uscita dal sistema--------------------------\n");
        close(fd);
    }
        return 0;
}
