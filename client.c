#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "client.h"

void saisirAdresse(Adresse *adr) {
    printf("  Rue         : ");
    scanf(" %79[^\n]", adr->rue);

    printf("  Ville       : ");
    scanf(" %49[^\n]", adr->ville);

    printf("  Code postal : ");
    scanf("%5s", adr->codePostal);

    printf("  Pays        : ");
    scanf(" %49[^\n]", adr->pays);
}

void afficherAdresse(const Adresse *adr) {
    printf("%s, %s %s, %s\n", adr->rue, adr->codePostal, adr->ville, adr->pays);
}

void mettreAJourPointsFidelite(Client *c, float montantPayeTTC) {
    if (montantPayeTTC > 0) {
        int points = (int)(montantPayeTTC / 10.0);
        c->pointsFidelite = c->pointsFidelite + points;
    }
}

void ajouterClient(Boutique *b) {
    int i;
    // Verification de la capacite du tableau dynamique (realloc)
    if (b->nbClients >= b->capaciteClients) {
        int nouvelleCapacite = b->capaciteClients + 5;
        Client *temp = (Client *) realloc(b->clients, nouvelleCapacite * sizeof(Client));
        if (temp == NULL) {
            printf("Erreur d'allocation memoire.\n");
            return;
        }
        b->clients = temp;
        b->capaciteClients = nouvelleCapacite;
    }

    Client *c = &b->clients[b->nbClients];
    
    c->idClient = b->idClientSuivant;
    b->idClientSuivant++; 

    printf("  Nom    : ");
    scanf(" %49[^\n]", c->nom);

    printf("  Prenom : ");
    scanf(" %49[^\n]", c->prenom);

    int ok = 0;
    while (ok == 0) {
        printf("  Email  : ");
        scanf("%79s", c->email);

        int aUnArobase = 0;
        int longueur = strlen(c->email);
        for (i = 0; i < longueur; i++) {
            if (c->email[i] == '@') {
                aUnArobase = 1;
                break;
            }
        }

        if (aUnArobase == 0) {
            printf("  [!] Email invalide, il manque le @. Reessayez.\n");
        } else {
            int existe = 0;
            for (i = 0; i < b->nbClients; i++) {
                if (strcmp(b->clients[i].email, c->email) == 0) {
                    existe = 1;
                    break;
                }
            }
            if (existe == 1) {
                printf("  [!] Cet email est deja utilise. Reessayez.\n");
            } else {
                ok = 1; 
            }
        }
    }

    printf("  Tel    : ");
    scanf("%14s", c->telephone);
    
    saisirAdresse(&c->adresse);

    c->pointsFidelite = 0;
    c->nbCommandes = 0;
    c->capaciteCommandes = 0;
    c->commandes = NULL;
    c->actif = 1;

    b->nbClients++;
    printf("  -> Client ajoute avec succes ! (ID : %d)\n", c->idClient);
}

void afficherListeClients(const Boutique *b) {
    int i;
    printf("\n=== REPERTOIRE DES CLIENTS (%s) ===\n", b->nom);
    printf("%-5s | %-20s | %-25s | %-8s\n", "ID", "Nom & Prenom", "Email", "Points");
    printf("------------------------------------------------------------------\n");
    for (i = 0; i < b->nbClients; i++) {
        if (b->clients[i].actif == 1) {
            char nomComplet[50];
            snprintf(nomComplet, sizeof(nomComplet), "%s %s", b->clients[i].prenom, b->clients[i].nom);
            printf("%-5d | %-20s | %-25s | %-8d\n",
                   b->clients[i].idClient, 
                   nomComplet,
                   b->clients[i].email, 
                   b->clients[i].pointsFidelite);
        }
    }
    printf("------------------------------------------------------------------\n\n");
}

void afficherFicheClient(const Boutique *b) {
    int id;
    int i;
    printf("  ID du client a afficher : ");
    if (scanf("%d", &id) != 1) return;

    for (i = 0; i < b->nbClients; i++) {
        if (b->clients[i].idClient == id) {
            const Client *c = &b->clients[i];
            
            printf("\n================ FICHE DU CLIENT ================\n");
            printf("  ID                 : %d\n", c->idClient);
            printf("  Nom & Prenom       : %s %s\n", c->prenom, c->nom);
            printf("  Email              : %s\n", c->email);
            printf("  Tel                : %s\n", c->telephone);
            printf("  Adresse            : ");
            afficherAdresse(&c->adresse);
            printf("  Points de fidelite : %d\n", c->pointsFidelite);
            printf("  Commandes passees  : %d\n", c->nbCommandes);
            printf("================================================\n\n");
            return;
        }
    }
    printf("  [!] Client introuvable.\n");
}
