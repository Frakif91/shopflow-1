#ifndef PROJECT_GROUP_MAGASIN_STATISTIQUES_H
#define PROJECT_GROUP_MAGASIN_STATISTIQUES_H

#include "types.h"
/* Calcul du chiffre d'affaires HT */
float calculerChiffreAffairesHT(Boutique *boutique);

/* Calcul du chiffre d'affaires TTC */
float calculerChiffreAffairesTTC(Boutique *boutique);

/* Afficher le chiffre d'affaires */
void afficherChiffreAffaires(Boutique *boutique);

/* Afficher les produits les plus vendus */
void afficherPalmaresProduits(Boutique *boutique);

/* Afficher les meilleurs clients */
void afficherPalmaresClients(Boutique *boutique);

/* Afficher les produits en alerte de stock */
void afficherAlertesStock(Boutique *boutique);

#endif
 