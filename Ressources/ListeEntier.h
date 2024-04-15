#ifndef ENTIER_H
#define ENTIER_H

typedef struct CelluleEntier {
    int val;
    struct CelluleEntier* suiv;
} CelluleEntier;

typedef struct ListeEntier {
    CelluleEntier* tete;
} ListeEntier;

ListeEntier* creerListeEntier();
void detruireListeEntier(ListeEntier* liste);
void ajouterEnTete(ListeEntier* liste, int val);

#endif
