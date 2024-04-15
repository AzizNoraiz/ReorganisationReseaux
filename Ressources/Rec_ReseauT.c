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

    srand(time(NULL));
    FILE *f=fopen("graphe_LC.txt","w");

    clock_t temps_initial, temps_final;
    double temps_cpu1;

    for(int i=500;i<=5000;i+=500){
        Reseau*r =NULL;
        printf("bien %d\n",i);
        Chaines* c =generationAleatoire(i,100,5000,5000);
        

        temps_initial = clock();
        r=reconstitueReseauListe(c);
        temps_final = clock();
        
        
        temps_cpu1 = ((double)(temps_final - temps_initial)) / CLOCKS_PER_SEC;

        //on ecrit dans le fichier de façon que dans chaque ligne on à le nombre de chaine et le temp
        fprintf(f,"%d %lf\n",i,temps_cpu1);

        free_Reseau(r);
        free_chaine(c);
    }
    

    fclose(f);
    printf("§§§§ le fichier est pret §§§§");
    return 0;
}