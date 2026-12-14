# gestione_biglietteria.c
Simulatore di biglietteria (C) | Progetto personale

**Descrizione generale del sistema:**

Il progetto definisce le specifiche di un sistema gestionale automatizzato per la vendita di titoli d'accesso online relativi ad un festival. Il sistema è progettato per regolamentare l'afflusso delle richieste, elaborare le transazioni in modo sequenziale, gestire i servizi accessori e archiviare i dati dei clienti che usufruiscono di promozioni aggiuntive.

**Architettura dei dati e strutture utilizzate:**

Il programma si basa sull'interazione di due strutture dati fondamentali per la gestione dei flussi di utenti:

•	Coda di Attesa (Struttura FIFO - First In, First Out): utilizzata per la gestione delle richieste di acquisto in tempo reale. I clienti vengono inseriti in coda a seguito del rilascio delle proprie generalità (Nome, Cognome) e del quantitativo di biglietti desiderato. Gli utenti vengono serviti rispettando rigorosamente l'ordine cronologico di arrivo.

•	Archivio Storico (Struttura Pila / LIFO - Last In, First Out): destinato alla memorizzazione dei clienti che scelgono di integrare il biglietto standard con servizi opzionali. La struttura a pila permette di tracciare l'archivio secondo una logica di inversione cronologica.

**Workflow operativo:**

**Fase 1: Accettazione e inserimento in coda:**

Il sistema acquisisce in input i dati identificativi dell'utente e il numero di biglietti richiesti, posizionando l'istanza del cliente in coda alla struttura FIFO.

**Fase 2: Processamento e servizio clienti:**

Il sistema avvia l'elaborazione dei clienti seguendo l'ordine di coda. Per ciascun utente servito si attivano i seguenti moduli:

1.	Verifica e rimozione: il cliente in testa alla coda viene preso in carico e la sua posizione viene contestualmente liberata.

2.	Configurazione opzioni: viene proposta la personalizzazione del pacchetto d'acquisto attraverso la selezione di servizi aggiuntivi (vincolati al numero di biglietti acquistati):

•	Menu pranzo 
•	Accesso a uno spettacolo extra
•	Pacchetto completo (menu + spettacolo). 

3.	Finalizzazione dell'Ordine: il sistema genera un numero univoco di ordinazione, calcola il corrispettivo economico totale e procede alla stampa della ricevuta/prezzo.

4.	Archiviazione Condizionale: se l'utente ha selezionato almeno una delle opzioni aggiuntive, la sua anagrafica viene inserita nella Pila (LIFO).

**Fase 3: Iterazione e aggiornamento:**

Una volta esaurita la coda corrente, il sistema esegue un controllo sui nuovi accessi telematici. Se vi sono nuove richieste registrate nel frattempo, queste vengono caricate nella coda FIFO per avviare un nuovo ciclo di elaborazione.

**Fase 4: Condizioni di terminazione e output finale**

Il canale di vendita e l'attività della biglietteria si considerano conclusi al verificarsi di una delle seguenti condizioni:

•	Esaurimento totale dei biglietti disponibili.

•	Chiusura manuale o programmata del canale di vendita da parte dell'amministratore.

All'atto della chiusura del sistema, si stampa l’archivio con l'elenco completo e ordinato di tutti i clienti che hanno usufruito delle opzioni aggiuntive.
