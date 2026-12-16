#include <stdio.h>
#include <string.h>
#include "../Headers/booking.h"

int menu(){
    int scelta;
    printf("---------------------------DASHBOARD-----------------------------\n");
    printf("---------------Scegli il comando da voler eseguire --------------\n");
    printf("1-Registra la prenotazione\n");
    printf("2-Visualizza le prenotazioni\n");
    printf("3-Esci\n");
    printf("Fai la tua scelta\n");
    fflush(stdout);
    if (scanf("%d",&scelta) != 1)
        return 3;

    printf("Stampa finita\n");
    return scelta;
}
