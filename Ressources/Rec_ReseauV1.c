#include "Reseau.h"
#include "Hachage.c"
#include "ArbreQuat.c"
#include "Chaine.h"
#include "SVGwriter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(){

    FILE *f=fopen("00014_burma.cha","r");

    Chaines* c=lectureChaines(f);

    clock_t temps_initial, temps_final;
    double temps_cpu1;

    
    Reseau*r =NULL;
    printf("temp de reconstitution :\n");
    
    temps_initial = clock();
        r=reconstitueReseauListe(c);
    temps_final = clock();
    temps_cpu1 = ((double)(temps_final - temps_initial)) / CLOCKS_PER_SEC;
    printf("\t\t\t\t liste chainée : %lf \n\n",temps_cpu1);
    free_Reseau(r);

    temps_initial = clock();
        r=reconstitueReseauArbre(c); 
    temps_final = clock();
    temps_cpu1 = ((double)(temps_final - temps_initial)) / CLOCKS_PER_SEC;
    printf("\t\t\t\t arbre quatenaire : %lf \n\n",temps_cpu1);
    free_Reseau(r);

    printf("\t\t\t\t table de Hachage : \n");
    for(int i=1;i<=8;i++){
        temps_initial = clock();
            r=reconstitueReseauHachage(c,i);  
        temps_final = clock();
        temps_cpu1 = ((double)(temps_final - temps_initial)) / CLOCKS_PER_SEC;
        printf("\t\t\t\t\t\t\t\t M=%d : %lf \n",i,temps_cpu1);
        free_Reseau(r);
    }

    free_chaine(c);

    return 0;
}