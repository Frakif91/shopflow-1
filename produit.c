#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "produit.h"

// 1. Ajouter un produit au catalogue avec controle d'unicite de la reference
int ajouterProduit(Boutique *b, char reference[], char designation[], char categorie[], float prixUnitaireHT, int quantiteStock, int seuilAlerte)
{
    int i;
    int nouvelleCapacite;
    Produit *temp = NULL;

    // Verification des contraintes de base
    if (strlen(reference) == 0 || strlen(designation) == 0 || strlen(categorie) == 0)
    {
        printf("Erreur : Les champs texte ne doivent pas etre vides.\n");
        return 0;
    }
    if (prixUnitaireHT <= 0 || quantiteStock < 0 || seuilAlerte < 0)
    {
        printf("Erreur : Les valeurs numeriques sont invalides.\n");
        return 0;
    }

    // Controle d'unicite sur tous les produits (meme si actif == 0)
    for (i = 0; i < b->nbProduits; i++)
    {
        if (strcmp(b->produits[i].reference, reference) == 0)
        {
            printf("Erreur : La reference %s existe deja dans le catalogue.\n", reference);
            return 0;
        }
    }

    // Verification de la capacite du tableau dynamique et realloc si plein
    if (b->nbProduits >= b->capaciteProduits)
    {
        if (b->capaciteProduits == 0)
        {
            nouvelleCapacite = 10;
        }
        else
        {
            nouvelleCapacite = b->capaciteProduits * 2;
        }

        temp = (Produit *) realloc(b->produits, nouvelleCapacite * sizeof(Produit));
        if (temp == NULL)
        {
            printf("Erreur d'allocation memoire (realloc).\n");
            return 0;
        }
        b->produits = temp;
        b->capaciteProduits = nouvelleCapacite;
    }

    // Remplissage de la nouvelle case a l'indice nbProduits (taille logique)
    strcpy(b->produits[b->nbProduits].reference, reference);
    strcpy(b->produits[b->nbProduits].designation, designation);
    strcpy(b->produits[b->nbProduits].categorie, categorie);
    b->produits[b->nbProduits].prixUnitaireHT = prixUnitaireHT;
    b->produits[b->nbProduits].quantiteStock = quantiteStock;
    b->produits[b->nbProduits].seuilAlerte = seuilAlerte;
    b->produits[b->nbProduits].actif = 1;

    // Incrementation de la taille logique
    b->nbProduits++;

    return 1;
}

// 2. Mettre a jour un produit (prix, stock, seuil d'alerte)
int mettreAJourProduit(Boutique *b, char reference[], float nouveauPrix, int nouveauStock, int nouveauSeuil)
{
    int i;

    for (i = 0; i < b->nbProduits; i++)
    {
        if (strcmp(b->produits[i].reference, reference) == 0 && b->produits[i].actif == 1)
        {
            if (nouveauPrix > 0)
            {
                b->produits[i].prixUnitaireHT = nouveauPrix;
            }
            if (nouveauStock >= 0)
            {
                b->produits[i].quantiteStock = nouveauStock;
            }
            if (nouveauSeuil >= 0)
            {
                b->produits[i].seuilAlerte = nouveauSeuil;
            }
            printf("Le produit %s a ete mis a jour avec succes.\n", reference);
            return 1;
        }
    }

    printf("Erreur : Produit actif %s introuvable.\n", reference);
    return 0;
}

// 3. Supprimer un produit (suppression logique : actif = 0)
int supprimerProduit(Boutique *b, char reference[])
{
    int i, c, cmd, l;
    int pos = -1;

    // Etape 1 : Chercher la position du produit dans le tableau
    for (i = 0; i < b->nbProduits; i++)
    {
        if (strcmp(b->produits[i].reference, reference) == 0)
        {
            pos = i;
            break;
        }
    }

    if (pos == -1)
    {
        printf("Erreur : Produit %s introuvable.\n", reference);
        return 0;
    }

    // Etape 2 : Verifier si le produit est dans une commande NON ANNULEE
    for (c = 0; c < b->nbClients; c++)
    {
        for (cmd = 0; cmd < b->clients[c].nbCommandes; cmd++)
        {
            if (strcmp(b->clients[c].commandes[cmd].statut, "ANNULEE") != 0)
            {
                for (l = 0; l < b->clients[c].commandes[cmd].nbLignes; l++)
                {
                    if (strcmp(b->clients[c].commandes[cmd].lignes[l].refProduit, reference) == 0)
                    {
                        printf("Suppression refusee : le produit %s est utilise dans la commande n°%d.\n",
                               reference, b->clients[c].commandes[cmd].numero);
                        return 0;
                    }
                }
            }
        }
    }

    // Etape 3 : Suppression logique
    b->produits[pos].actif = 0;
    printf("Le produit %s a ete desactive (suppression logique).\n", reference);
    return 1;
}

// 4. Afficher la liste complete du catalogue avec valorisation du stock
void afficherCatalogue(Boutique *b)
{
    int i;
    float valorisationTotale = 0.0;
    float valeurLigne = 0.0;

    printf("\n=== CATALOGUE DES PRODUITS (%s) ===\n", b->nom);
    printf("Ref\t\tDesignation\t\tCategorie\tPrix HT\tStock\tSeuil\tStatut\n");
    printf("------------------------------------------------------------------------------------------\n");

    for (i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1)
        {
            valeurLigne = b->produits[i].prixUnitaireHT * b->produits[i].quantiteStock;
            valorisationTotale = valorisationTotale + valeurLigne;

            printf("%s\t%-20s\t%-12s\t%.2f\t%d\t%d\tACTIF\n",
                   b->produits[i].reference,
                   b->produits[i].designation,
                   b->produits[i].categorie,
                   b->produits[i].prixUnitaireHT,
                   b->produits[i].quantiteStock,
                   b->produits[i].seuilAlerte);
        }
        else
        {
            printf("%s\t%-20s\t%-12s\t%.2f\t%d\t%d\tINACTIF\n",
                   b->produits[i].reference,
                   b->produits[i].designation,
                   b->produits[i].categorie,
                   b->produits[i].prixUnitaireHT,
                   b->produits[i].quantiteStock,
                   b->produits[i].seuilAlerte);
        }
    }

    printf("------------------------------------------------------------------------------------------\n");
    printf("Valorisation totale du stock actif : %.2f EUR HT\n\n", valorisationTotale);
}

// 5. Rechercher un produit par reference exacte ou par mot-cle dans la designation
void rechercherProduit(Boutique *b, char recherche[])
{
    int i, j, k;
    int trouve = 0;
    int correspondanceMotCle;
    int lenDesignation, lenRecherche;

    printf("\n=== RESULTATS DE RECHERCHE POUR : %s ===\n", recherche);

    for (i = 0; i < b->nbProduits; i++)
    {
        // Verification 1 : Reference exacte avec strcmp (vu dans CM7)
        if (strcmp(b->produits[i].reference, recherche) == 0)
        {
            printf("Ref: %s | %s | Categorie: %s | Prix: %.2f EUR | Stock: %d | Actif: %d\n",
                   b->produits[i].reference, b->produits[i].designation,
                   b->produits[i].categorie, b->produits[i].prixUnitaireHT,
                   b->produits[i].quantiteStock, b->produits[i].actif);
            trouve = 1;
        }
        else
        {
            // Verification 2 : Mot-cle dans la designation avec strlen et boucles (vu dans CM5 / CM7)
            lenDesignation = strlen(b->produits[i].designation);
            lenRecherche = strlen(recherche);
            correspondanceMotCle = 0;

            for (j = 0; j <= lenDesignation - lenRecherche; j++)
            {
                k = 0;
                while (k < lenRecherche && b->produits[i].designation[j + k] == recherche[k])
                {
                    k++;
                }
                if (k == lenRecherche)
                {
                    correspondanceMotCle = 1;
                    break;
                }
            }

            if (correspondanceMotCle == 1)
            {
                printf("Ref: %s | %s | Categorie: %s | Prix: %.2f EUR | Stock: %d | Actif: %d\n",
                       b->produits[i].reference, b->produits[i].designation,
                       b->produits[i].categorie, b->produits[i].prixUnitaireHT,
                       b->produits[i].quantiteStock, b->produits[i].actif);
                trouve = 1;
            }
        }
    }

    if (trouve == 0)
    {
        printf("Aucun produit ne correspond a votre recherche.\n");
    }
}

// 6. Afficher les produits en alerte de stock (quantiteStock <= seuilAlerte)
void afficherAlertesStock(Boutique *b)
{
    int i;
    int nbAlertes = 0;

    printf("\n=== ALERTES DE REAPPROVISIONNEMENT ===\n");
    for (i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1 && b->produits[i].quantiteStock <= b->produits[i].seuilAlerte)
        {
            printf("[ALERTE] %s - %s : Stock = %d (Seuil = %d)\n",
                   b->produits[i].reference,
                   b->produits[i].designation,
                   b->produits[i].quantiteStock,
                   b->produits[i].seuilAlerte);
            nbAlertes++;
        }
    }

    if (nbAlertes == 0)
    {
        printf("Aucun produit n'est en alerte de stock.\n");
    }
    printf("\n");
}
