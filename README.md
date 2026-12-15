
Vogliamo realizzare un sistema di visite mediche per la regione toscana ( simile a Doctorlib, mio dottore ecc…)
I compiti principali del server sono:
Accettare le richieste dei client
Gestire le relative richieste
Mantenere un archivio delle prenotazione sia passate che attuali (database con le prenotazioni) .
Ogni prenotazione deve contenere almeno questi metadati:
- ID Prenotazione
- Data
- Ora inizio
- Ora fine
- Richiedente ( un esempio: CF oppure Nome e cognome) 
- Stato: Accettata, rifiutata, in attesa.
Qui abbiamo intenzione di creare l'entita dottore, utente, e poi prenotazione
Dobbiamo fare una fase di login
Abbiamo 2 figure:
- Amministratore ( Admin)
- Client ( paziente)
L'amministratore controlla
- tutte le prenotazione ed approva
- rifiutare le richieste
- verificare eventuali conflitti di prenotazioni
IL client puo solo inviare le richieste di prenotazione e visualizzare le proprie richieste tramite ricerca per campi ( un esempio tramite stato,data) .
Gestione delle risorse concorrenti (ad esempio prenotazioni dello stesso orario) --> Solo ed esclusivamente da parte del server.

 Se si vuole possiamo gestire la coda delle prenotazioni delle richieste. Ovvero che se una prenotazione viene annullata 
 e abbiamo piu client che volevano quella prenotazione, dobbiamo assegnarla al primo client che ha fatto la richiesta.

 Interfaccia Grafica? ( Ci penseremo dopo ) 
