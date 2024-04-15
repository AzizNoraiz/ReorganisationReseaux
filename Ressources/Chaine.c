#include "Chaine.h"
#include "SVGwriter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


//Fonction pour lire les chaines à partir d'un fichier 
Chaines* lectureChaines(FILE *f){
    Chaines *chaine= (Chaines*)malloc(sizeof(Chaines));
    int tmp;
    char s[40];

    fscanf(f, "%s %d ", s,&tmp);//lecture du nombre de chaine
    chaine->nbChaines=tmp;

    fscanf(f, "%s %d ", s,&tmp);//lecture du nombre maximal de fibre par cable
    chaine->gamma=tmp;
    
    chaine->chaines=NULL;

    
    
    for(int chaine_index=0 ; chaine_index < chaine->nbChaines ; chaine_index++){
        CellChaine *ch= (CellChaine*)malloc(sizeof(CellChaine));

        int num;
        int nb_point;

        
        fscanf(f, "%d %d ", &num,&nb_point);

        ch->numero=num;
        ch->suiv= chaine->chaines;
        chaine->chaines=ch;

        
        for(int pt_index=0; pt_index<nb_point ; pt_index++){

            double x;
            double y;
            fscanf(f,"%lf %lf",&x,&y);

            CellPoint* p_nouv=(CellPoint*)malloc(sizeof(CellPoint));

            p_nouv->x=x;
            p_nouv->y=y;

            p_nouv->suiv=ch->points;
            ch->points=p_nouv;

            
        }

    }
    return chaine; 
}

//Fonction pour écrire les chaines dans un fichier
void ecrireChaines(Chaines *C, FILE *f) {
    fprintf(f, "NbChaine %d\n", C->nbChaines);
    fprintf(f, "gamma %d\n", C->gamma);
    CellChaine *tmp_ch = C->chaines;
    while (tmp_ch) {
        fprintf(f, "%d ", tmp_ch->numero);
        CellPoint *tmp_pt = tmp_ch->points;
        int nb_pts = 0;
        char* buff = malloc(1000 * sizeof(char)); // Allocate memory for buff
        if (buff == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        while (tmp_pt) {
            sprintf(buff + strlen(buff), "%.0lf %.0lf ", tmp_pt->x, tmp_pt->y); // Append to buff
            nb_pts++;
            tmp_pt = tmp_pt->suiv;
        }
        fprintf(f, "%d ", nb_pts);
        fprintf(f, "%s \n", buff);
        free(buff); // Free allocated memory
        tmp_ch = tmp_ch->suiv;
    }
}

//Fonction d'affichage d'une chaine sous le format image SVG
void afficheChainesSVG(Chaines *C, char* nomInstance){
    double maxx=0,maxy=0,minx=1e6,miny=1e6;
    CellChaine *ccour;
    CellPoint *pcour;
    double precx,precy;
    SVGwriter svg;
    ccour=C->chaines;
    while (ccour!=NULL){
        pcour=ccour->points;
        while (pcour!=NULL){
            if (maxx<pcour->x) maxx=pcour->x;
            if (maxy<pcour->y) maxy=pcour->y;
            if (minx>pcour->x) minx=pcour->x;
            if (miny>pcour->y) miny=pcour->y;  
            pcour=pcour->suiv;
        }
    ccour=ccour->suiv;
    }
    SVGinit(&svg,nomInstance,500,500);
    ccour=C->chaines;
    while (ccour!=NULL){
        pcour=ccour->points;
        SVGlineRandColor(&svg);
        SVGpoint(&svg,500*(pcour->x-minx)/(maxx-minx),500*(pcour->y-miny)/(maxy-miny)); 
        precx=pcour->x;
        precy=pcour->y;  
        pcour=pcour->suiv;
        while (pcour!=NULL){
            SVGline(&svg,500*(precx-minx)/(maxx-minx),500*(precy-miny)/(maxy-miny),500*(pcour->x-minx)/(maxx-minx),500*(pcour->y-miny)/(maxy-miny));
            SVGpoint(&svg,500*(pcour->x-minx)/(maxx-minx),500*(pcour->y-miny)/(maxy-miny));
            precx=pcour->x;
            precy=pcour->y;    
            pcour=pcour->suiv;
        }
        ccour=ccour->suiv;
    }
    SVGfinalize(&svg);
}

double longueurChaine(CellChaine *c){
    if(!(c->points)){
        return 0;
    }
    CellPoint *tmp=c->points;
    double len=0;
    while(tmp->suiv){
        CellPoint *tmp2=tmp->suiv;
        len+=sqrt(pow(tmp2->x-tmp->x,2)+pow(tmp2->y-tmp->y,2));
        tmp=tmp->suiv;
    }
    return len;
}

double longueurTotale(Chaines *C){
    if(!(C->chaines)){
        return 0;
    }
    CellChaine *tmp=C->chaines;
    double len=0;
    while(tmp){
        len+=longueurChaine(tmp);
        tmp=tmp->suiv;
    }
    return len;
}

int comptePointsTotal(Chaines *C){
    CellChaine *tmp=C->chaines;
    int nb_pts=0;
    while (tmp){
        CellPoint *tmp2=tmp->points;
        while (tmp2){
            nb_pts+=1;
            tmp2=tmp2->suiv;
        }
        tmp=tmp->suiv;
    }
    return nb_pts;
}

Chaines* generationAleatoire(int nbChaines, int nbPointsChaine, int xmax, int ymax) {
    Chaines* res = (Chaines*)malloc(sizeof(Chaines));
    if (res == NULL) {
        // Gestion de l'échec d'allocation
        return NULL;
    }

    // Initialisation des champs de la structure Chaines
    res->gamma = 1000;
    res->nbChaines = nbChaines;
    res->chaines = NULL; // Initialise la liste de chaînes à NULL

    for (int i = 0; i < nbChaines; i++) {
        CellChaine* c = (CellChaine*)malloc(sizeof(CellChaine));
        if (c == NULL) {
            // Gestion de l'échec d'allocation
            free_chaine(res); // Libère la mémoire déjà allouée
            return NULL;
        }

        c->numero = i + 1;
        c->points = NULL; // Initialise la liste de points à NULL

        // Génération aléatoire des points de la chaîne
        for (int j = 0; j < nbPointsChaine; j++) {
            CellPoint* p = (CellPoint*)malloc(sizeof(CellPoint));
            if (p == NULL) {
                // Gestion de l'échec d'allocation
                free_chaine(res); // Libère la mémoire déjà allouée
                return NULL;
            }
            
            // Initialisation aléatoire des coordonnées des points
            p->x = random() % xmax;
            p->y = random() % ymax;
            p->suiv = c->points;
            c->points = p;
        }

        // Insertion de la chaîne en tête de la liste de chaînes
        c->suiv = res->chaines;
        res->chaines = c;
    }

    return res;
}


void free_chaine(Chaines* c){

    CellChaine* tmp=c->chaines;
    while (tmp){
        CellPoint* tmp2=tmp->points;
        while (tmp2){
           CellPoint* tmp3=tmp2->suiv;
           free(tmp2);
           tmp2=tmp3;
        }
        CellChaine* tmp1=tmp->suiv;
        free(tmp);
        tmp=tmp1;
        
    }
    free(c); 
}