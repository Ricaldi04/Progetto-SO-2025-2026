#define MAX_STR 50

typedef enum{
    STATO_ATTESA,
    STATO_APPROVATA,
    STATO_RIFIUTATA
} STATO;

// 

typedef enum{
    User,
    Admin,
}RUOLO;

typedef struct{
    char username [MAX_STR];
    char password [MAX_STR];
    RUOLO ruoloUtente;
} Utente;

typedef struct {
    unsigned int ID_prenotazione;
    char data[11];
    char ora_inizio[6];
    char ora_fine [6];
    Utente utente;
    char descrizione[1000];
    STATO stato;
} prenotazione;

