#ifndef CLIENT_H
#define CLIENT_H

#include "types.h"

void saisirAdresse(Adresse *adr);
void afficherAdresse(const Adresse *adr);
void mettreAJourPointsFidelite(Client *c, float montantPayeTTC);
void ajouterClient(Boutique *b);
void afficherListeClients(const Boutique *b);
void afficherFicheClient(const Boutique *b);

#endif