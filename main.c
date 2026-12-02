/* main.c - Point d'entree de l'application ShopFlow */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "produit.h"
#include "client.h"
#include "initialisation.h"

static int lireChoix(void)
{
    int choix;
    printf("  Votre choix : ");
    if (scanf("%d", &choix) != 1)
    {
        while (getchar() != '\n');
        return -1;
    }
    return choix;
}

static void stubCreerCommande(Boutique *b)        { (void)b; printf("  [STUB] creerCommande - a implementer dans commande.c\n"); }
static void stubAfficherUneCommande(Boutique *b)  { (void)b; printf("  [STUB] afficherUneCommande - a implementer dans commande.c\n"); }
static void stubModifierStatutCommande(Boutique *b){ (void)b; printf("  [STUB] modifierStatutCommande - a implementer dans commande.c\n"); }
static void stubAnnulerCommande(Boutique *b)      { (void)b; printf("  [STUB] annulerCommande - a implementer dans commande.c\n"); }

static void stubChiffreAffaires(Boutique *b)      { (void)b; printf("  [STUB] afficherChiffreAffaires - a implementer dans statistique.c\n"); }
static void stubPalmaresProduits(Boutique *b)     { (void)b; printf("  [STUB] palmaresProduits (Top 5) - a implementer dans statistique.c\n"); }
static void stubPalmaresClients(Boutique *b)      { (void)b; printf("  [STUB] palmaresClients - a implementer dans statistique.c\n"); }

static void menuProduits(Boutique *b)
{
    int choix;
    char reference[12];
    char designation[60];
    char categorie[30];
    float prix;
    int stock, seuil;

    do
    {
        printf("\n===== GESTION DES PRODUITS =====\n");
        printf("  1. Ajouter un produit\n");
        printf("  2. Modifier un produit\n");
        printf("  3. Supprimer un produit (logique)\n");
        printf("  4. Afficher le catalogue\n");
        printf("  5. Rechercher un produit\n");
        printf("  6. Afficher les alertes de stock\n");
        printf("  0. Retour au menu principal\n");
        choix = lireChoix();

        switch (choix)
        {
            case 1:
                printf("\n--- Ajout d'un produit ---\n");
                printf("  Reference (ex: PRD-0009) : ");
                scanf("%11s", reference);
                printf("  Designation              : ");
                scanf(" %59[^\n]", designation);
                printf("  Categorie                : ");
                scanf(" %29[^\n]", categorie);
                printf("  Prix unitaire HT (EUR)   : ");
                scanf("%f", &prix);
                printf("  Quantite en stock        : ");
                scanf("%d", &stock);
                printf("  Seuil d'alerte           : ");
                scanf("%d", &seuil);

                if (ajouterProduit(b, reference, designation, categorie, prix, stock, seuil))
                {
                    printf("  -> Produit ajoute avec succes !\n");
                }
                break;

            case 2:
                printf("\n--- Modification d'un produit ---\n");
                printf("  Reference du produit a modifier : ");
                scanf("%11s", reference);
                printf("  Nouveau prix HT (> 0, ou -1 pour ne pas changer) : ");
                scanf("%f", &prix);
                printf("  Nouveau stock (>= 0, ou -1 pour ne pas changer)  : ");
                scanf("%d", &stock);
                printf("  Nouveau seuil (>= 0, ou -1 pour ne pas changer)  : ");
                scanf("%d", &seuil);

                mettreAJourProduit(b, reference, prix, stock, seuil);
                break;

            case 3:
                printf("\n--- Suppression logique d'un produit ---\n");
                printf("  Reference du produit a supprimer : ");
                scanf("%11s", reference);
                supprimerProduit(b, reference);
                break;

            case 4:
                afficherCatalogue(b);
                break;

            case 5:
                printf("\n--- Recherche de produit ---\n");
                printf("  Entrez une reference exacte ou un mot-cle : ");
                scanf(" %59[^\n]", designation);
                rechercherProduit(b, designation);
                break;

            case 6:
                afficherAlertesStock(b);
                break;

            case 0:
                break;

            default:
                printf("  [!] Choix invalide. Veuillez reessayer.\n");
                break;
        }
    } while (choix != 0);
}

static void menuClients(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES CLIENTS =====\n");
        printf("  1. Ajouter un client\n");
        printf("  2. Afficher la liste des clients\n");
        printf("  3. Afficher la fiche detaillee d'un client\n");
        printf("  0. Retour au menu principal\n");
        choix = lireChoix();

        switch (choix)
        {
            case 1: ajouterClient(b);        break;
            case 2: afficherListeClients(b); break;
            case 3: afficherFicheClient(b);  break;
            case 0: break;
            default: printf("  [!] Choix invalide.\n"); break;
        }
    } while (choix != 0);
}

static void menuCommandes(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES COMMANDES =====\n");
        printf("  1. Creer une commande\n");
        printf("  2. Afficher une commande\n");
        printf("  3. Modifier le statut d'une commande\n");
        printf("  4. Annuler une commande\n");
        printf("  0. Retour au menu principal\n");
        choix = lireChoix();

        switch (choix)
        {
            case 1: stubCreerCommande(b);         break;
            case 2: stubAfficherUneCommande(b);   break;
            case 3: stubModifierStatutCommande(b);break;
            case 4: stubAnnulerCommande(b);       break;
            case 0: break;
            default: printf("  [!] Choix invalide.\n"); break;
        }
    } while (choix != 0);
}

static void menuStatistiques(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== STATISTIQUES =====\n");
        printf("  1. Chiffre d'affaires global\n");
        printf("  2. Palmares des produits (Top 5)\n");
        printf("  3. Palmares des clients\n");
        printf("  0. Retour au menu principal\n");
        choix = lireChoix();

        switch (choix)
        {
            case 1: stubChiffreAffaires(b);  break;
            case 2: stubPalmaresProduits(b); break;
            case 3: stubPalmaresClients(b);  break;
            case 0: break;
            default: printf("  [!] Choix invalide.\n"); break;
        }
    } while (choix != 0);
}

int main(void)
{
    int choix;
    Boutique maBoutique;

    printf("====================================================\n");
    printf("          SHOPFLOW - Boutique en ligne             \n");
    printf("====================================================\n");
    printf("Chargement du jeu de donnees de test en memoire...\n");
    
    initialiserDonneesTest(&maBoutique);
    printf("Initialisation terminee avec succes.\n");

    do
    {
        printf("\n================ MENU PRINCIPAL ================\n");
        printf("  1. Gestion des produits\n");
        printf("  2. Gestion des clients\n");
        printf("  3. Gestion des commandes\n");
        printf("  4. Statistiques\n");
        printf("  0. Quitter l'application\n");
        printf("================================================\n");
        choix = lireChoix();

        switch (choix)
        {
            case 1:
                menuProduits(&maBoutique);
                break;
            case 2:
                menuClients(&maBoutique);
                break;
            case 3:
                menuCommandes(&maBoutique);
                break;
            case 4:
                menuStatistiques(&maBoutique);
                break;
            case 0:
                printf("\nFermeture de ShopFlow...\n");
                break;
            default:
                printf("  [!] Choix invalide.\n");
                break;
        }
    } while (choix != 0);

    printf("Liberation de la memoire allouee...\n");
    detruireBoutique(&maBoutique);
    printf("Memoire nettoyee. Au revoir !\n");

    return EXIT_SUCCESS;
}
