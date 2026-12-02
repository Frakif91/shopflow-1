#include <stdio.h>
#include "commande.h"

void calculCommande(Commande *commande) {

    if (commande == NULL) {
        return;
    }

    // 1. Calcul du montant brut HT
    commande->montantBrutHT = 0;

    for (int i = 0; i < commande->nbLignes; i++) {

        commande->lignes[i].sousTotalHT =
                commande->lignes[i].quantite *
                commande->lignes[i].prixUnitaireHT;

        commande->montantBrutHT +=
                commande->lignes[i].sousTotalHT;
    }

    // Arrondi au centime (evite les erreurs de float autour des paliers)
    commande->montantBrutHT =
            (int)(commande->montantBrutHT * 100 + 0.5f) / 100.0f;
    //Les float stockent mal certaines décimales : 99,99 peut être stocké comme 99,98999. Cela peut fausser un test comme < 100. Cette ligne arrondit au centime en trois temps :
    //1.	* 100 : 99,99 devient 9999,0 (ou 9998,99).
   // 2.	+ 0.5f puis (int) : on ajoute 0,5 et on coupe les décimales, ce qui arrondit à l’entier le plus proche. On obtient 9999.
    //3.	/ 100.0f : on revient en euros, soit 99,99. Le .0f est important : avec / 100, la division se ferait en entier et on perdrait les décimales.
    //Cette technique ne marche que pour des montants positifs, ce qui est le cas ici.

    // 2. Détermination de la remise
    if (commande->montantBrutHT < 100) {
        commande->tauxRemise = 0;
    }
    else if (commande->montantBrutHT < 300) {
        commande->tauxRemise = 5;
    }
    else if (commande->montantBrutHT < 600) {
        commande->tauxRemise = 10;
    }
    else {
        commande->tauxRemise = 15;
    }

    // 3. Calcul du montant de la remise
    commande->montantRemise =
        commande->montantBrutHT *
            commande->tauxRemise / 100;
    commande->montantRemise =
            (int)(commande->montantRemise * 100 + 0.5f) / 100.0f;

    // 4. Calcul du montant HT après remise
    commande->montantHT =
        commande->montantBrutHT -
        commande->montantRemise;

    // 5. Calcul de la TVA
    commande->montantTVA =
        commande->montantHT * 0.20f;
    commande->montantTVA =
            (int)(commande->montantTVA * 100 + 0.5f) / 100.0f;

    // 6. Calcul des frais de port
    if (commande->montantBrutHT < 60) {
        commande->fraisPort = 5.90f;
    }
    else {
        commande->fraisPort = 0;
    }

    // 7. Calcul du montant TTC
    commande->montantTTC =
            commande->montantHT +
            commande->montantTVA +
            commande->fraisPort;
}
