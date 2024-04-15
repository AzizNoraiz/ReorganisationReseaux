#include <stdio.h>
#include <stdlib.h>
#include "ListeEntier.h"


ListeEntier* creerListeEntier() {
    ListeEntier* liste = (ListeEntier*)malloc(sizeof(ListeEntier));
    if (liste == NULL) {
        printf("Erreur lors de l'allocation de la liste d'entiers.\n");
        exit(EXIT_FAILURE);
    }
    liste->tete = NULL;
    return liste;
}

void detruireListeEntier(ListeEntier* liste) {
    if (liste == NULL) return;
    CelluleEntier* courant = liste->tete;
    while (courant != NULL) {
        CelluleEntier* suivant = courant->suiv;
        free(courant);
        courant = suivant;
    }
    free(liste);
}

void ajouterEnTete(ListeEntier* liste, int val) {
    CelluleEntier* nouvelleCellule = (CelluleEntier*)malloc(sizeof(CelluleEntier));
    if (nouvelleCellule == NULL) {
        printf("Erreur lors de l'allocation d'une nouvelle cellule.\n");
        exit(EXIT_FAILURE);
    }
    nouvelleCellule->val = val;
    nouvelleCellule->suiv = liste->tete;
    liste->tete = nouvelleCellule;
}