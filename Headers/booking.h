#define MAX_STR 50

int login(void);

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
} UTENTE;

typedef struct {
    unsigned int ID_prenotazione;
    char data[11];
    char ora_inizio[6];
    char ora_fine [6];
    UTENTE utente;
    char note[1000];
    STATO stato;
} prenotazione;

