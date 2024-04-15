#ifndef __HACHAGE_H__
#define __HACHAGE_H__
#include "Reseau.h"
#include "Chaine.h"

typedef struct{
  int nbElement; //pas necessaire ici
  int tailleMax;
  CellNoeud** T;
} TableHachage ;

double Cle(double x,double y);
int FonctionHachage (double k, int M);
Noeud* rechercheCreeNoeudHachage(Reseau* R, TableHachage*H, double x, double y);
Reseau* reconstitueReseauHachage(Chaines *C, int M);
#endif
