#include <stdio.h>
#include <string.h>
#include "../Client/clientHeaders/rete.h"
#define FILE_MEDICI "Database/medici-db"

int invia_medici(int fd)
{
    FILE *f = fopen(FILE_MEDICI, "r");
    if (f == NULL) {
        perror("Apertura medici-db");
        return invia(fd, "ERR|Elenco medici non disponibile");
    }
    char riga[256];
    int esito = invia(fd, "OK|MEDICI");
    while (esito == 0 && fgets(riga, sizeof(riga), f) != NULL) {
        riga[strcspn(riga, "\r\n")] = '\0';  // invia() aggiunge già '\n'
        //qui se non ci fosse questo cambio a fine riga, si richierebbe di saltare 2 righe
        //il /r e il return per windows
        if (riga[0] != '\0')
            esito = invia(fd, riga);
    }
    fclose(f);
    return esito == 0 ? invia(fd, "FINE") : -1;
}
