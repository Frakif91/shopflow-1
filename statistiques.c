#include <stdio.h>
#include <string.h>
#include "statistiques.h"
//Calculer le chiffre d'affaires HT//
float calculerChiffreAffairesHT(Boutique *boutique) {

    float chiffreAffaires = 0;

    for (int i = 0; i < boutique->nbClients; i++) {

        Client *client = &boutique->clients[i];

        for (int j = 0; j < client->nbCommandes; j++) {

            Commande *commande = &client->commandes[j];

            /* Les commandes annulées ne comptent pas */
            if (strcmp(commande->statut, "ANNULEE") != 0) {

                chiffreAffaires += commande->montantHT;
            }
        }
    }

    return chiffreAffaires;
}
//Calculer le chiffre d'affaires TTC//
float calculerChiffreAffairesTTC(Boutique *boutique) {

    float chiffreAffaires = 0;

    for (int i = 0; i < boutique->nbClients; i++) {

        Client *client = &boutique->clients[i];

        for (int j = 0; j < client->nbCommandes; j++) {

            Commande *commande = &client->commandes[j];

            if (strcmp(commande->statut, "ANNULEE") != 0) {

                chiffreAffaires += commande->montantTTC;
            }
        }
    }

    return chiffreAffaires;
}
//Afficher le chiffre d'affaires//

void afficherChiffreAffaires(Boutique *boutique) {

    float caHT = calculerChiffreAffairesHT(boutique);
    float caTTC = calculerChiffreAffairesTTC(boutique);

    printf("\n===== CHIFFRE D'AFFAIRES =====\n");
    printf("Chiffre d'affaires HT : %.2f euros\n", caHT);
    printf("Chiffre d'affaires TTC : %.2f euros\n", caTTC);
}
//Afficher les alertes de stock//

void afficherAlertesStock(Boutique *boutique) {

    printf("\n===== ALERTES DE STOCK =====\n");

    for (int i = 0; i < boutique->nbProduits; i++) {

        Produit *produit = &boutique->produits[i];

        if (produit->actif == 1 &&
            produit->quantiteStock <= produit->seuilAlerte) {

            printf("Produit : %s\n", produit->designation);
            printf("Stock actuel : %d\n", produit->quantiteStock);
            printf("Seuil d'alerte : %d\n\n",
                   produit->seuilAlerte);
            }
    }
}