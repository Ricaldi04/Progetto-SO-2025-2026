// Parte preprocessorale
#ifndef booking_h // controlla se bookinh.h è definito
#define booking_h // definisce subito booking.h

// HEAD
#define MAX_STR 50
#define MAX_NOTA 256

typedef enum{
    STATO_ATTESA, // 0
    STATO_APPROVATA, // 1
    STATO_RIFIUTATA // 2
} STATO;

typedef enum{
    RUOLO_USER_STANDARD, // 0
    RUOLO_ADMIN, // 1
} RUOLO;

typedef struct{
    int id;
    char Nome[51];
    char Cognome[51];
    char CF[17];
    char data_di_nascita[11];
    char luogo_di_nascita[51];
}ANAGRAFICA;

typedef struct{
    int id;
    char username [MAX_STR];
    char password [MAX_STR];
    RUOLO ruolo; // standard o admin
} UTENTE;

typedef struct {
    unsigned int id_prenotazione;
    char data[11];
    char ora_inizio[6];
    char ora_fine [6];
    char richiedente[MAX_STR]; // username basta per identificare paziente
    char nota[MAX_NOTA];
    STATO stato;
} PRENOTAZIONE;

#endif
