#include "Chaine.h"
#include "SVGwriter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main(){
    
    FILE *f=fopen("00014_burma.cha","r");

    Chaines* c=lectureChaines(f);

    afficheChainesSVG(c, "free");


    printf("la longeure de chaines: %lf \n le nombre de pts: %d \n",longueurTotale(c),comptePointsTotal(c));
    printf("gamma %d \nnombre %d \n",c->gamma,c->nbChaines);


    CellChaine* tmp=c->chaines;
    while(tmp){
        printf("%d ",tmp->numero);
        CellPoint *tmp1=tmp->points;
        while(tmp1)
        {
            printf("%lf %lf ",tmp1->x,tmp1->y);
            tmp1=tmp1->suiv;
        }
        printf("\n");
        tmp=tmp->suiv;
    }
    fclose(f);
    /*FILE *f2=fopen("test.cha","w");
    ecrireChaines(c,f2);
    fclose(f2);*/
    

    return 0;
}