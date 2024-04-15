#include "Reseau.h"
#include "Chaine.h"
#include "SVGwriter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Fonction pour rechercher ou créer un noeud
Noeud* rechercheCreeNoeudListe(Reseau *R, double x, double y){
    CellNoeud *noeud_courant=R->noeuds;
    while(noeud_courant){
        if(noeud_courant->nd->x==x && noeud_courant->nd->y==y){
            return noeud_courant->nd;
        }
        noeud_courant=noeud_courant->suiv;
    }
    Noeud *n=(Noeud *)malloc(sizeof(Noeud));
    if (n == NULL) {
        return NULL;
    }

    n->num=R->nbNoeuds+1;
    n->x=x;
    n->y=y;
    n->voisins=NULL;
    R->nbNoeuds++;
    CellNoeud* new=(CellNoeud*)malloc(sizeof(CellNoeud));
    if (new == NULL) {
        free(n); // Libération de la mémoire allouée pour le nœud en cas d'erreur
        return NULL;
    }
    new->nd=n;
    new->suiv=R->noeuds;
    R->noeuds=new;

    return n;
}

//fonction pour inserer un noeud dans la liste des voisins d'un autre noeud
void insertion_noeud(CellNoeud **voisins,Noeud *n){
    CellNoeud *cellnoeud=(CellNoeud*)malloc(sizeof(CellNoeud));
    if (cellnoeud == NULL) {
        return;
    }
    cellnoeud->nd=n;
    cellnoeud->suiv=*voisins;
    *voisins=cellnoeud;
}

//Fonction pour vérifier si un noeud est deja voisin d'un autre noeud 
int voisin_verif(CellNoeud *voisins,Noeud *n){
    //on vérifie si noeud n est déja dans la liste des voisins
    CellNoeud *tmp=voisins;
    while(tmp){
        if(tmp->nd == n){
            return 0;
        }
        tmp=tmp->suiv;
    }
    return 1;
}

//Fonction pour reconstituer un  réseau à partir d'une chaines en utilisant une liste 
Reseau* reconstitueReseauListe(Chaines *C){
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
        Noeud *noeud1=rechercheCreeNoeudListe(reseau,courant_point->x,courant_point->y);
        CellCommodite *commodite=(CellCommodite*)malloc(sizeof(CellCommodite));
        commodite->extrA=noeud1;
        while(courant_point->suiv){

            noeud2=rechercheCreeNoeudListe(reseau,courant_point->suiv->x,courant_point->suiv->y);
            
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
    return reseau;
}

int nbCommodites(Reseau *R){
    int res=0;
    CellCommodite *tmp=R->commodites;
    while(tmp){
        res=res+1;
        tmp=tmp->suiv;
    }
    return res;
}


int nbLiaisons(Reseau *R){
    int res=0;
    CellNoeud* tmp_cell_nd=R->noeuds;
    int *flag_tab=(int*)calloc((R->nbNoeuds),sizeof(int));
    
    while (tmp_cell_nd) {
        CellNoeud* tmp_nd=tmp_cell_nd->nd->voisins;
        while (tmp_nd){
            Noeud* tmp=tmp_nd->nd;
            if(flag_tab[(tmp->num)-1]==0){
                res++;
            }
            tmp_nd=tmp_nd->suiv;
        }
        flag_tab[(tmp_cell_nd->nd->num)-1]=1;
        tmp_cell_nd=tmp_cell_nd->suiv;
    }
    free(flag_tab);
    return res;
}

//Fonction pour écrire le réseau dans  un fichier
void ecrireReseau(Reseau *R, FILE *f){
    //les premiers lignes
    fprintf(f, "NbNoeuds : %d\n",R->nbNoeuds);
    fprintf(f, "NbLiaisons : %d\n",nbLiaisons(R));
    fprintf(f, "NbCommodites : %d\n",nbCommodites(R));
    fprintf(f, "Gamma : %d\n",R->gamma);
    fprintf(f, "\n");

    //les noeuds
    CellNoeud* tmp=R->noeuds;
    while (tmp){
        fprintf(f, "v %d %lf %lf\n",tmp->nd->num,tmp->nd->x,tmp->nd->y);
        tmp=tmp->suiv;
    }
    fprintf(f, "\n");

    //les liaisons (meme methode que nbliaison)

    CellNoeud* tmp_cell_nd=R->noeuds;
    int *flag_tab=(int*)calloc((R->nbNoeuds),sizeof(int));
    
    while (tmp_cell_nd) {
        CellNoeud* tmp_nd=tmp_cell_nd->nd->voisins;
        while (tmp_nd){
            Noeud* tmp=tmp_nd->nd;
            if(flag_tab[(tmp->num)-1]==0){
                fprintf(f,"l %d %d \n",tmp_cell_nd->nd->num,tmp_nd->nd->num);
            }
            tmp_nd=tmp_nd->suiv;
        }
        flag_tab[(tmp_cell_nd->nd->num)-1]=1;
        tmp_cell_nd=tmp_cell_nd->suiv;
    }
    free(flag_tab);


    fprintf(f, "\n");
    //les commodités
    CellCommodite* tmp2=R->commodites;
    while (tmp2)
    {
      fprintf(f, "k %d %d \n",tmp2->extrA->num,tmp2->extrB->num);
      tmp2=tmp2->suiv  ;
    }
    
    

}

void free_Reseau(Reseau * R){
    //supprimer les commodites (pas les extrimitees)

    CellCommodite* tmp_com=R->commodites;
    while(tmp_com){
        CellCommodite* tmp_com2=tmp_com->suiv;
        free(tmp_com);
        tmp_com=tmp_com2;
    }

    //supprimer les noeud (on commence d'abord de supprimer les Cellnoued de voisin)

    CellNoeud* tmp_cell=R->noeuds;
    while(tmp_cell){
        Noeud* tmp_nd=tmp_cell->nd;
        CellNoeud* tmp_vois=tmp_nd->voisins;
        while(tmp_vois){
            CellNoeud* tmp=tmp_vois->suiv;
            free(tmp_vois);
            tmp_vois=tmp;
        }
        free(tmp_nd);

        CellNoeud* tmp1=tmp_cell->suiv;
        free(tmp_cell);
        tmp_cell=tmp1;
    }
    free(R);
}

void afficheReseauSVG(Reseau *R, char* nomInstance){
    CellNoeud *courN,*courv;
    SVGwriter svg;
    double maxx=0,maxy=0,minx=1e6,miny=1e6;

    courN=R->noeuds;
    while (courN!=NULL){
        if (maxx<courN->nd->x) maxx=courN->nd->x;
        if (maxy<courN->nd->y) maxy=courN->nd->y;
        if (minx>courN->nd->x) minx=courN->nd->x;
        if (miny>courN->nd->y) miny=courN->nd->y;
        courN=courN->suiv;
    }
    SVGinit(&svg,nomInstance,500,500);
    courN=R->noeuds;
    while (courN!=NULL){
        SVGpoint(&svg,500*(courN->nd->x-minx)/(maxx-minx),500*(courN->nd->y-miny)/(maxy-miny));
        courv=courN->nd->voisins;
        while (courv!=NULL){
            if (courv->nd->num<courN->nd->num)
                SVGline(&svg,500*(courv->nd->x-minx)/(maxx-minx),500*(courv->nd->y-miny)/(maxy-miny),500*(courN->nd->x-minx)/(maxx-minx),500*(courN->nd->y-miny)/(maxy-miny));
            courv=courv->suiv;
        }
        courN=courN->suiv;
    }
    SVGfinalize(&svg);
}