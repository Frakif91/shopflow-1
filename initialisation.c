#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "initialisation.h"

// Fonction interne simple pour calculer les montants d'une commande lors de l'initialisation
void calculerMontantsInit(Commande *c)
{
    int i;
    c->montantBrutHT = 0.0;

    for (i = 0; i < c->nbLignes; i++)
    {
        c->lignes[i].sousTotalHT = c->lignes[i].quantite * c->lignes[i].prixUnitaireHT;
        c->montantBrutHT = c->montantBrutHT + c->lignes[i].sousTotalHT;
    }

    // Determination du palier de remise sur le montant HT brut
    if (c->montantBrutHT < 100.0)
    {
        c->tauxRemise = 0.0;
    }
    else if (c->montantBrutHT < 300.0)
    {
        c->tauxRemise = 5.0;
    }
    else if (c->montantBrutHT < 600.0)
    {
        c->tauxRemise = 10.0;
    }
    else
    {
        c->tauxRemise = 15.0;
    }

    c->montantRemise = c->montantBrutHT * (c->tauxRemise / 100.0);
    c->montantHT = c->montantBrutHT - c->montantRemise;
    c->montantTVA = c->montantHT * 0.20;

    // Frais de port : 5.90 EUR, offerts a partir de 60 EUR HT brut
    if (c->montantBrutHT >= 60.0)
    {
        c->fraisPort = 0.0;
    }
    else
    {
        c->fraisPort = 5.90;
    }

    c->montantTTC = c->montantHT + c->montantTVA + c->fraisPort;
}

// 1. Chargement en memoire du jeu de donnees de demonstration obligatoire
void initialiserDonneesTest(Boutique *b)
{
    int i;

    strcpy(b->nom, "ShopFlow");
    b->numeroSuivant = 1001;
    b->idClientSuivant = 1;

    // =========================================================================
    // 1. CATALOGUE : Allocation dynamique de 10 emplacements (8 produits)
    // Contrainte : 8 produits, >= 3 categories, dont >= 2 en alerte de stock
    // =========================================================================
    b->capaciteProduits = 10;
    b->produits = (Produit *) malloc(b->capaciteProduits * sizeof(Produit));
    if (b->produits == NULL)
    {
        printf("Erreur d'allocation memoire pour les produits.\n");
        return;
    }
    b->nbProduits = 0;

    Produit modeleProduits[8] = {
        {"PRD-0001", "Clavier mecanique",   "Informatique", 79.90,  42, 10, 1},
        {"PRD-0002", "Souris sans fil",     "Informatique", 24.50,   8, 15, 1}, // En alerte (8 <= 15)
        {"PRD-0003", "Ecran 27 pouces",     "Informatique", 199.00,  6,  5, 1},
        {"PRD-0004", "Casque audio",        "Audio",        89.90,  25, 10, 1},
        {"PRD-0005", "Enceinte Bluetooth",  "Audio",        59.90,  12,  8, 1},
        {"PRD-0006", "Cable HDMI 2 m",      "Accessoires",   9.90, 120, 30, 1},
        {"PRD-0007", "Hub USB-C 7 ports",   "Accessoires",  49.90,   4, 10, 1}, // En alerte (4 <= 10)
        {"PRD-0008", "Disque SSD 1 To",     "Stockage",    109.00,  18,  6, 1}
    };

    for (i = 0; i < 8; i++)
    {
        b->produits[b->nbProduits] = modeleProduits[i];
        b->nbProduits++;
    }

    // =========================================================================
    // 2. CLIENTS : Allocation dynamique de 8 emplacements (5 clients)
    // =========================================================================
    b->capaciteClients = 8;
    b->clients = (Client *) malloc(b->capaciteClients * sizeof(Client));
    if (b->clients == NULL)
    {
        printf("Erreur d'allocation memoire pour les clients.\n");
        return;
    }
    b->nbClients = 0;

    Client modeleClients[5] = {
        {1, "Bernard", "Julie",  "j.bernard@mail.fr", "0612345678", {"12 rue de la Paix", "Paris", "75002", "France"}, 0, 0, 2, NULL, 1},
        {2, "Martin",  "Thomas", "t.martin@mail.fr",  "0623456789", {"45 avenue Victor Hugo", "Lyon", "69002", "France"}, 0, 0, 2, NULL, 1},
        {3, "Dubois",  "Clara",  "c.dubois@mail.fr",  "0634567890", {"8 boulevard Haussmann", "Paris", "75009", "France"}, 0, 0, 2, NULL, 1},
        {4, "Petit",   "Lucas",  "l.petit@mail.fr",   "0645678901", {"3 place Bellecour", "Lyon", "69001", "France"}, 0, 0, 2, NULL, 1},
        {5, "Moreau",  "Emma",   "e.moreau@mail.fr",  "0656789012", {"19 rue Nationale", "Lille", "59800", "France"}, 0, 0, 2, NULL, 1}
    };

    for (i = 0; i < 5; i++)
    {
        b->clients[i] = modeleClients[i];
        b->clients[i].commandes = (Commande *) malloc(b->clients[i].capaciteCommandes * sizeof(Commande));
        b->nbClients++;
    }
    b->idClientSuivant = 6;

    // =========================================================================
    // 3. COMMANDES : 6 commandes couvrant les 4 statuts,
    // dont >= 2 commandes de 3 lignes ou plus, et >= 1 commande >= 600 EUR HT
    // =========================================================================

    // --- Commande 1 (Client 1 - LIVREE - 3 lignes) ---
    Commande c1;
    c1.numero = b->numeroSuivant++;
    c1.idClient = 1;
    c1.dateCommande.jour = 12; c1.dateCommande.mois = 3; c1.dateCommande.annee = 2026;
    strcpy(c1.statut, "LIVREE");
    c1.capaciteLignes = 3;
    c1.nbLignes = 3;
    c1.lignes = (LigneCommande *) malloc(c1.capaciteLignes * sizeof(LigneCommande));
    c1.lignes[0] = (LigneCommande){"PRD-0001", "Clavier mecanique", 1, 79.90, 0};
    c1.lignes[1] = (LigneCommande){"PRD-0002", "Souris sans fil", 2, 24.50, 0};
    c1.lignes[2] = (LigneCommande){"PRD-0006", "Cable HDMI 2 m", 3, 9.90, 0};
    c1.adresseLivraison = b->clients[0].adresse;
    calculerMontantsInit(&c1);
    b->clients[0].commandes[b->clients[0].nbCommandes++] = c1;
    b->clients[0].pointsFidelite += (int)(c1.montantTTC / 10);

    // --- Commande 2 (Client 2 - EXPEDIEE - Depasse 600 EUR HT : 4 ecrans = 796 EUR HT) ---
    Commande c2;
    c2.numero = b->numeroSuivant++;
    c2.idClient = 2;
    c2.dateCommande.jour = 15; c2.dateCommande.mois = 3; c2.dateCommande.annee = 2026;
    strcpy(c2.statut, "EXPEDIEE");
    c2.capaciteLignes = 2;
    c2.nbLignes = 2;
    c2.lignes = (LigneCommande *) malloc(c2.capaciteLignes * sizeof(LigneCommande));
    c2.lignes[0] = (LigneCommande){"PRD-0003", "Ecran 27 pouces", 4, 199.00, 0};
    c2.lignes[1] = (LigneCommande){"PRD-0008", "Disque SSD 1 To", 1, 109.00, 0};
    c2.adresseLivraison = b->clients[1].adresse;
    calculerMontantsInit(&c2);
    b->clients[1].commandes[b->clients[1].nbCommandes++] = c2;
    b->clients[1].pointsFidelite += (int)(c2.montantTTC / 10);

    // --- Commande 3 (Client 3 - EN_COURS - 3 lignes) ---
    Commande c3;
    c3.numero = b->numeroSuivant++;
    c3.idClient = 3;
    c3.dateCommande.jour = 20; c3.dateCommande.mois = 4; c3.dateCommande.annee = 2026;
    strcpy(c3.statut, "EN_COURS");
    c3.capaciteLignes = 4;
    c3.nbLignes = 3;
    c3.lignes = (LigneCommande *) malloc(c3.capaciteLignes * sizeof(LigneCommande));
    c3.lignes[0] = (LigneCommande){"PRD-0004", "Casque audio", 1, 89.90, 0};
    c3.lignes[1] = (LigneCommande){"PRD-0005", "Enceinte Bluetooth", 1, 59.90, 0};
    c3.lignes[2] = (LigneCommande){"PRD-0007", "Hub USB-C 7 ports", 2, 49.90, 0};
    c3.adresseLivraison = b->clients[2].adresse;
    calculerMontantsInit(&c3);
    b->clients[2].commandes[b->clients[2].nbCommandes++] = c3;
    b->clients[2].pointsFidelite += (int)(c3.montantTTC / 10);

    // --- Commande 4 (Client 4 - ANNULEE - 1 ligne) ---
    Commande c4;
    c4.numero = b->numeroSuivant++;
    c4.idClient = 4;
    c4.dateCommande.jour = 22; c4.dateCommande.mois = 4; c4.dateCommande.annee = 2026;
    strcpy(c4.statut, "ANNULEE");
    c4.capaciteLignes = 2;
    c4.nbLignes = 1;
    c4.lignes = (LigneCommande *) malloc(c4.capaciteLignes * sizeof(LigneCommande));
    c4.lignes[0] = (LigneCommande){"PRD-0008", "Disque SSD 1 To", 2, 109.00, 0};
    c4.adresseLivraison = b->clients[3].adresse;
    calculerMontantsInit(&c4);
    b->clients[3].commandes[b->clients[3].nbCommandes++] = c4;
    // Commande annulee : pas de points de fidelite

    // --- Commande 5 (Client 5 - LIVREE - Petit montant < 60 EUR avec frais de port) ---
    Commande c5;
    c5.numero = b->numeroSuivant++;
    c5.idClient = 5;
    c5.dateCommande.jour = 2; c5.dateCommande.mois = 5; c5.dateCommande.annee = 2026;
    strcpy(c5.statut, "LIVREE");
    c5.capaciteLignes = 2;
    c5.nbLignes = 1;
    c5.lignes = (LigneCommande *) malloc(c5.capaciteLignes * sizeof(LigneCommande));
    c5.lignes[0] = (LigneCommande){"PRD-0002", "Souris sans fil", 1, 24.50, 0};
    c5.adresseLivraison = b->clients[4].adresse;
    calculerMontantsInit(&c5);
    b->clients[4].commandes[b->clients[4].nbCommandes++] = c5;
    b->clients[4].pointsFidelite += (int)(c5.montantTTC / 10);

    // --- Commande 6 (Client 1 - EN_COURS - 2 lignes) ---
    Commande c6;
    c6.numero = b->numeroSuivant++;
    c6.idClient = 1;
    c6.dateCommande.jour = 10; c6.dateCommande.mois = 5; c6.dateCommande.annee = 2026;
    strcpy(c6.statut, "EN_COURS");
    c6.capaciteLignes = 2;
    c6.nbLignes = 2;
    c6.lignes = (LigneCommande *) malloc(c6.capaciteLignes * sizeof(LigneCommande));
    c6.lignes[0] = (LigneCommande){"PRD-0001", "Clavier mecanique", 2, 79.90, 0};
    c6.lignes[1] = (LigneCommande){"PRD-0004", "Casque audio", 2, 89.90, 0};
    c6.adresseLivraison = b->clients[0].adresse;
    calculerMontantsInit(&c6);
    b->clients[0].commandes[b->clients[0].nbCommandes++] = c6;
    b->clients[0].pointsFidelite += (int)(c6.montantTTC / 10);
}

// 2. Liberation complete de la memoire (ordre inverse de l'allocation, comme vu au CM6)
void detruireBoutique(Boutique *b)
{
    int i, j;

    // 1. Liberer les lignes de chaque commande de chaque client, puis le tableau de commandes
    for (i = 0; i < b->nbClients; i++)
    {
        for (j = 0; j < b->clients[i].nbCommandes; j++)
        {
            free(b->clients[i].commandes[j].lignes);
            b->clients[i].commandes[j].lignes = NULL;
        }
        free(b->clients[i].commandes);
        b->clients[i].commandes = NULL;
    }

    // 2. Liberer le tableau des clients et le tableau des produits
    free(b->clients);
    b->clients = NULL;

    free(b->produits);
    b->produits = NULL;
}
