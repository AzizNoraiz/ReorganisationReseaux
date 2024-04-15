#include <stdio.h>
#include <stdlib.h>
#include "ArbreQuat.h"

//Fonction pour déterminer les coordonées minimales et maximales des points dans les chaine
void chaineCoordMinMax(Chaines* C, double* xmin, double* ymin, double* xmax, double* ymax){
    CellChaine *tmp=C->chaines;
    while (tmp){
        if(tmp->points->x < *xmin){
            *xmin=tmp->points->x;
        }
        if(tmp->points->y < *ymin){
            *ymin=tmp->points->y;
        }
        if(tmp->points->x > *xmax){
            *xmax=tmp->points->x;
        }
        if(tmp->points->y > *ymax){
            *ymax=tmp->points->y;
        }
        tmp=tmp->suiv;
    }
    
}

//Fonction de création d'un nouvelle arbre
ArbreQuat* creerArbreQuat(double xc, double yc, double coteX,double coteY){
    ArbreQuat* ab=(ArbreQuat*)malloc(sizeof(ArbreQuat));
    if (ab == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for quadtree.\n");
        return NULL; // Return NULL to indicate failure
    }
    
    ab->xc=xc;
    ab->yc=yc;
    ab->coteX=coteX;
    ab->coteY=coteY;
    ab->noeud=NULL;
    ab->no=NULL;
    ab->ne=NULL;
    ab->so=NULL;
    ab->se=NULL;
    return ab;
}

void insererNoeudArbre(Noeud* n, ArbreQuat** a, ArbreQuat* parent){

    if(*a==NULL){
        if(n->x >= parent->xc){
            if (n->y >= parent->yc){
            *a=creerArbreQuat(parent->xc+parent->coteX/4 ,parent->yc+parent->coteY/4 , parent->coteX/2,parent->coteY/2);
            }
            else{
                *a=creerArbreQuat(parent->xc+parent->coteX/4 ,parent->yc-parent->coteY/4 , parent->coteX/2,parent->coteY/2);
            }
        }

        else {
            if(n->y >= parent->yc){
                *a=creerArbreQuat(parent->xc-parent->coteX/4 ,parent->yc+parent->coteY/4 , parent->coteX/2,parent->coteY/2);
            }
            else {
                *a=creerArbreQuat(parent->xc-parent->coteX/4 ,parent->yc-parent->coteY/4 , parent->coteX/2,parent->coteY/2);
            }

        }
         (*a)->noeud=n;
    }
    //Cas ou l'arbre contient deja un noeud ,deplacer le noeud existant et inserer le nouveau noeud
    else if ((*a)->noeud != NULL){
        Noeud* tmp=(*a)->noeud;
        (*a)->noeud=NULL;

        insererNoeudArbre(n,a , parent);

        insererNoeudArbre(tmp, a, parent);

    }

    else{//L'arbre contient d'autres sous arbres ,on insére le noeud dans le sous arbre approprié
        if((n->x >= (*a)->xc) && (n->y >= (*a)->yc)){
            insererNoeudArbre(n, &((*a)->ne), *a);
        }
        else if((n->x <= (*a)->xc) && (n->y >= (*a)->yc)){
            insererNoeudArbre(n, &((*a)->no), *a);
        }
        else if((n->x >= (*a)->xc) && (n->y <= (*a)->yc)){
            insererNoeudArbre(n, &((*a)->se), *a);
        }
        else{
            insererNoeudArbre(n, &((*a)->so), *a);           
        }
    }
}

//Fonction qui créer un nouveau noeud dans le réseau 
Noeud* CreeNoeudArbre(Reseau *R, double x, double y){
    Noeud *n=(Noeud *)malloc(sizeof(Noeud));
    if (n == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for node.\n");
        return NULL; // Return NULL to indicate failure
    }
    n->num=R->nbNoeuds+1;
    n->x=x;
    n->y=y;
    n->voisins=NULL;
    R->nbNoeuds++;
    CellNoeud* new=(CellNoeud*)malloc(sizeof(CellNoeud));
    if (new == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for cell.\n");
        free(n); // Free previously allocated memory for the node
        return NULL; // Return NULL to indicate failure
    }
    new->nd=n;
    new->suiv=R->noeuds;
    R->noeuds=new;

    return n;
}

//Fonction qui recherche ou créer un nouveau noeud dans le réseau 
Noeud* rechercheCreeNoeudArbre(Reseau* R, ArbreQuat** a, ArbreQuat* parent, double x, double y){

    if (*a==NULL){
        Noeud* n1=CreeNoeudArbre(R, x, y);
        insererNoeudArbre(n1,a,parent);
        return n1;
    }
    else if ((*a)->noeud != NULL){
        if(((*a)->noeud->x==x) && ((*a)->noeud->y==y)){
            return (*a)->noeud;
        }
        else {
            Noeud* n2=CreeNoeudArbre(R, x, y);
            insererNoeudArbre(n2,a,parent);
            return n2;
        }
    }
    else {
        if((x >= (*a)->xc) && (y >= (*a)->yc)){
            return rechercheCreeNoeudArbre(R, &((*a)->ne), *a, x,  y);
        }
        else if((x <= (*a)->xc) && (y >= (*a)->yc)){
            return rechercheCreeNoeudArbre(R, &((*a)->no), *a, x,  y);
        }
        else if((x >= (*a)->xc) && (y <= (*a)->yc)){
            return rechercheCreeNoeudArbre(R, &((*a)->se), *a, x,  y);
        }
        else{
            return rechercheCreeNoeudArbre(R, &((*a)->so), *a, x,  y);    
        }
    }
}



Reseau* reconstitueReseauArbre(Chaines* C){
    //creation de l'arbre 
    //1-detemination des limite 
    double xmin=0,xmax=0,ymin=0,ymax=0;  
    

    chaineCoordMinMax( C, &xmin, &ymin, &xmax, &ymax);
    double xc=0, yc=0, coteX=0, coteY=0;
    coteX=xmax-xmin;
    coteY=ymax-ymin;
    xc=(xmax+xmin)/2;
    yc=(ymax+ymin)/2;
    //2 creation de l'arbre
    
    ArbreQuat* a=creerArbreQuat( xc,  yc,  coteX, coteY);

    //creation de reseau (meme etapes que les autres fonct de reconstitution )
    Reseau *reseau=(Reseau*)malloc(sizeof(Reseau));
    if(reseau==NULL){
        return NULL;
    }
    reseau->nbNoeuds=0;
    reseau->gamma=C->gamma;
    reseau->noeuds=NULL;
    reseau->commodites=NULL;
    

    CellChaine *chaine=C->chaines;
    while(chaine){
        
        CellPoint*courant_point=chaine->points;
        //CellPoint *point=(CellPoint*)malloc(sizeof(CellPoint));
        Noeud *noeud2=NULL;
        Noeud *noeud1=rechercheCreeNoeudArbre(reseau,&a,NULL,courant_point->x,courant_point->y);
        CellCommodite *commodite=(CellCommodite*)malloc(sizeof(CellCommodite));
        commodite->extrA=noeud1;
        while(courant_point->suiv){
            
            noeud2=rechercheCreeNoeudArbre(reseau,&a,NULL,courant_point->suiv->x,courant_point->suiv->y);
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
    //liberation de l'arbre 
    free_arbre(a);
    return reseau;
}
void free_arbre(ArbreQuat* arbre){
    if (arbre == NULL) {
        return;  // Si l'arbre est déjà vide, pas besoin de libérer
    }

    // libérer récursivement les sous-arbres
    free_arbre(arbre->so);
    free_arbre(arbre->se);
    free_arbre(arbre->no);
    free_arbre(arbre->ne);

    // libérer la mémoire occupée par la structure elle-même
    free(arbre);
}