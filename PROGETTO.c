#include <stdio.h>
#include <stdlib.h>

#define MAX_BIGLIETTI 1000

struct Cliente {
    char nome[20];
    char cognome[20];
    int nb;
    int seriale;
    int scelta;
    struct Cliente *prossimo;
};

typedef struct Cliente cliente;

int isEmpty(cliente* q);
void enqueue(cliente **head, cliente **tail);
void dequeue(cliente **head, cliente **tail);
char *menu ();
void push(cliente **headstack,cliente **head);
int intero(char *messaggio, int *scelta);

int main() {
    cliente *testaptr = NULL;
    cliente *codaptr = NULL;
    cliente *tstackptr = NULL;
    int biglietti = MAX_BIGLIETTI;
    int ciclo = 1;
    int n = 0;
    int prova;

    printf("=== SISTEMA BIGLIETTERIA EVENTO ===\n");
    printf("Biglietti disponibili: %d\n", biglietti);

    // Il ciclo continua finché ci sono biglietti e ci sono persone
    while (biglietti > 0 && n != -1) {
        printf("\n--- CICLO %d ---\n", ciclo);
        // Nel main: passa &n (l'indirizzo di memoria di n)
		while (!intero("\nNuovi clienti in arrivo? (0 se nessuno) (-1 per chiudere la biglietteria): ", &n)) {
    		printf("Input non valido! Inserisci un numero intero.\n");
		}

        for (int i = 0; i < n; i++) {
        	printf("\nRegistrazione cliente\n");
            enqueue(&testaptr, &codaptr);
        }

        // Servizio clienti in coda
        while(!isEmpty(testaptr)) {
        	printf("\nServizio cliente %s %s\n", testaptr->nome, testaptr->cognome);
        	
            if (testaptr->nb <= biglietti) {
            	while(!intero(menu(), &testaptr->scelta)){
            			printf("Input non valido! Inserisci un numero intero.\n");
				};
        
				while(testaptr->scelta != 1 && testaptr->scelta != 2 && testaptr->scelta != 3 && testaptr->scelta != 4){
					printf("Il numero inserito non e' tra quelli del menu, inserire un numero tra 1 e 4\n\n");
					printf(menu());
                	scanf("%d", &testaptr->scelta);
				}
                
                switch(testaptr->scelta){
                	case 1:
					printf("\nPrezzo totale: %d$\n", testaptr->nb * 10);
                	break;
                	
                	case 2:
                	printf("\nPrezzo totale: %d$\n", testaptr->nb * 20);
                	break;
                	
                	case 3:
                	printf("\nPrezzo totale: %d$\n", testaptr->nb * 17);	
                	break;
                	
                	case 4:
                	printf("\nPrezzo totale: %d$\n", testaptr->nb * 23);
                	break;
            }
            
            	if (testaptr->scelta >= 2 && testaptr->scelta <= 4){
            		push(&tstackptr, &testaptr);
				}
				
                testaptr->seriale = MAX_BIGLIETTI - biglietti + 1;
                biglietti -= testaptr->nb;
                printf("Biglietti acquistati con successo!\n");
                
                // Rimuove il cliente solo DOPO averlo servito con successo
                dequeue(&testaptr, &codaptr); 
            } 
			
			else {
                printf("Biglietti insufficienti per la richiesta di %s %s (Richiesti: %d, Disponibili: %d)\n", 
                       testaptr->nome, testaptr->cognome, testaptr->nb, biglietti);
                printf("Il cliente viene fatto uscire dalla coda.\n");
                dequeue(&testaptr, &codaptr); // Rimosso perché non può essere servito
            }
            
			printf("Biglietti rimasti: %d\n", biglietti);
        } 
        
        ciclo++;           
    }

    printf("\n--- BIGLIETTI ESAURITI O CHIUSURA SISTEMA ---\n");
}

int isEmpty(cliente* q) {
    return q == NULL;
}

void enqueue(cliente **head, cliente **tail) {
    cliente *c = malloc(sizeof(cliente));
    if (c != NULL) {     
        printf("Nome cliente: ");
        scanf("%19s", c->nome);
        printf("Cognome cliente: ");
        scanf("%19s", c->cognome);
        while(!intero("Biglietti richiesti: ", &c->nb)){
        	printf("Input non valido! Inserisci un numero intero.\n");
		};
        c->prossimo = NULL;
        
        if (isEmpty(*head)) {
            *head = c;
        } 
		
		else {
            (*tail)->prossimo = c;
        }

        *tail = c;        
    } 
	
	else {
        printf("Errore di allocazione memoria!\n");
    }
}

void dequeue(cliente **head, cliente **tail) {
	
    if (isEmpty(*head)) {
        printf("La coda e' gia' vuota!\n");
        return;
    }

    cliente *tempo = *head;
    *head = (*head)->prossimo;        
    
    if (*head == NULL) {
        *tail = NULL;
    }
    
    printf("Cliente servito: %s %s\nNumero seriale biglietto:%d\n", tempo->nome, tempo->cognome, tempo->seriale);
    free(tempo);
}

char* menu(){
	return "Clicca 1 per comprare il biglietto di entrata senza opzioni aggiuntive\nClicca 2 per aggiungere un menu pranzo\nClicca 3 per aggiungere lo spettacolo\nClicca 4 per aggiungere entrambe le opzioni\n\n";
}

void push(cliente **headstack,cliente **head){
	cliente *new = malloc(sizeof(cliente));
	
	if (new != NULL) {
		*new=**head;
		new->prossimo=NULL;
		
		if(isEmpty(*headstack)){
			*headstack=new;
		}
		
		else{
			new->prossimo=*headstack;
			*headstack=new;
		}
		
		printf("Il cliente %s %s ha scelto opzioni aggiuntive\n", (*headstack)->nome, (*headstack)->cognome);
	}
	
	else {
        printf("Errore di allocazione memoria!\n");
    }
	
}

int intero(char *messaggio, int *scelta) {
    printf("%s", messaggio);
    int esito = scanf("%d", scelta); 
    // Svuota eventuali caratteri non numerici rimasti nel buffer fino all'Invio
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    return esito == 1; // Restituisce 1 (vero) solo se ha letto un intero valido, 0 altrimenti
}
