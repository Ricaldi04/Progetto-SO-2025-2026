// Parte preprocessorale
#ifndef BOOKING_H // controlla se bookinh.h è definito
#define BOOKING_H // definisce subito booking.h

// HEAD
#define MAX_STR 50
#define MAX_NOTA 256
#define MAX_UTENTI 999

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
<<<<<<< HEAD:Headers/booking.h
    char Nome[51];
    char Cognome[51];
    char CF[17];
    char data_di_nascita[11];
    char luogo_di_nascita[51];
}ANAGRAFICA;

typedef struct{
    int id;
=======
>>>>>>> main:generalHeaders/prenotazione.h
    char username [MAX_STR];
    char password [MAX_STR];
    char codice_fiscale[17];
    char data_nascita[11];  // GG-MM-AAAA
    char luogo_nascita[MAX_STR];
    RUOLO ruolo; // Standard o admin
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
