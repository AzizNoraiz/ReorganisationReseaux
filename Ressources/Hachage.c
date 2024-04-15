#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Hachage.h"

//Fonction qui retoune une clé de type flottant
double Cle(double x, double y) {
  return y + (double) ( (x+y) *(x+y+1))/2;
}

//Fonction de Hachage avec M taille de la table de hachage
int FonctionHachage (double k, int M) {//Retourne la valeur hachée à partir de la clé
    double A = (sqrt (5) -1)/2;
    return (long int) (M*(k*A- (long int) (k*A))) ;
}

//Fonction qui créer un noeud
Noeud* CreeNoeudHchage(Reseau *R, double x, double y){
    Noeud *n=(Noeud *)malloc(sizeof(Noeud));
    n->num=R->nbNoeuds+1;
    n->x=x;
    n->y=y;
    n->voisins=NULL;
    R->nbNoeuds++;
    CellNoeud* new=(CellNoeud*)malloc(sizeof(CellNoeud));
    new->nd=n;
    new->suiv=R->noeuds;
    R->noeuds=new;

    return n;
}

//Fonction qui recherche un noeud dans le reseau le retourne si il le trouve sinon le créer
Noeud* rechercheCreeNoeudHachage(Reseau* R, TableHachage* H, double x, double y){

    double k_chercher =Cle(x, y);
    double epsilon = 0.0001;
    int case_nb =FonctionHachage( k_chercher , H->tailleMax);

    CellNoeud* tmp=H->T[case_nb];//Chaque case contient un noeud
    while (tmp){
        if ((fabs(tmp->nd->x-x) < epsilon)&&(fabs(tmp->nd->y-y)<epsilon)){
            return tmp->nd;
        }
        tmp=tmp->suiv;
    }
    
    //insertion de noeud si on le trouve pas 
    //1 -dans le reseau 
    Noeud* n=CreeNoeudHchage(R,x,y);

    //2 -dans la table de hachage 
    

    CellNoeud* new=(CellNoeud*)malloc(sizeof(CellNoeud));
    new->nd=n;
    new->suiv=H->T[case_nb];
    H->T[case_nb]=new;
    H->nbElement++;
    return n;
}




Reseau* reconstitueReseauHachage(Chaines *C, int M){
   
    Reseau *reseau=(Reseau*)malloc(sizeof(Reseau));
    if(reseau==NULL){
        return NULL;
    }
    reseau->nbNoeuds=0;
    reseau->gamma=C->gamma;
    reseau->noeuds=NULL;
    reseau->commodites=NULL;
    
    TableHachage* H=(TableHachage*)malloc(sizeof(TableHachage));
    H->nbElement=0;
    H->tailleMax=M;
    H->T=malloc(M*sizeof(CellNoeud));
        if (H->T == NULL) {
        free(H);
        free(reseau);
        return NULL;
    }
    for (int i = 0; i < M; i++) {
        H->T[i] = NULL;
    }
    
    CellChaine *chaine=C->chaines;
    while(chaine){
        
        CellPoint*courant_point=chaine->points;
        //CellPoint *point=(CellPoint*)malloc(sizeof(CellPoint));
        Noeud *noeud2=NULL;
        
        Noeud *noeud1=rechercheCreeNoeudHachage(reseau,H,courant_point->x,courant_point->y);
        
        CellCommodite *commodite=(CellCommodite*)malloc(sizeof(CellCommodite));
        commodite->extrA=noeud1;
        
        while(courant_point->suiv){
            noeud2=rechercheCreeNoeudHachage(reseau,H,courant_point->suiv->x,courant_point->suiv->y);
            if (voisin_verif(noeud2->voisins,noeud1)){//vérifier si la liaisaon existe déja 
                insertion_noeud(&(noeud2->voisins),noeud1);
                insertion_noeud(&(noeud1->voisins),noeud2);
            }
            courant_point=courant_point->suiv;
            noeud1=noeud2;
        }
        
        commodite->extrB=noeud2;
        commodite->suiv=reseau->commodites;
        reseau->commodites=commodite;
        chaine=chaine->suiv;

    }
    free(H->T);
    free(H);
    return reseau;
}

