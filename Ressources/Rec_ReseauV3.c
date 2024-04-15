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
    //tester la vitesse de Liste chainée 
    for(int i=500;i<=5000;i+=500){
        Reseau*r =NULL;
        Chaines* c =generationAleatoire(i,10,5000,5000);
        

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

    //tester la vitesse de la table de chachage 

    FILE *f2=fopen("graphe_HACHAGE.txt","w");


    for(int i=500;i<=5000;i+=500){
        fprintf(f2,"%d ",i);
        int j= 1;
        while(j<=10010){
            Reseau*r =NULL;
            
            Chaines* c =generationAleatoire(i,10,5000,5000);
        

            temps_initial = clock();
            r=reconstitueReseauHachage(c,j);
            temps_final = clock();
        
        
            temps_cpu1 = ((double)(temps_final - temps_initial)) / CLOCKS_PER_SEC;

            //on ecrit dans le fichier de façon que dans chaque ligne on à le nombre de chaine et le temp
            fprintf(f2,"%lf ",temps_cpu1);

            free_Reseau(r);
            free_chaine(c);
            j=j*10;
        }
        fprintf(f2,"\n");
    }
    fclose(f2);

  FILE *f3=fopen("graphe_ABR.txt","w");


    //tester la vitesse de l'arbre quaternaire 
    for(int i=500;i<=5000;i+=500){
        Reseau*r =NULL;
        
        Chaines* c =generationAleatoire(i,10,5000,5000);
        

        temps_initial = clock();
        r=reconstitueReseauArbre(c);
        temps_final = clock();
        
        
        temps_cpu1 = ((double)(temps_final - temps_initial)) / CLOCKS_PER_SEC;

        //on ecrit dans le fichier de façon que dans chaque ligne on à le nombre de chaine et le temp
        fprintf(f3,"%d %lf\n",i,temps_cpu1);

        free_Reseau(r);
        free_chaine(c);
    }
    fclose(f3);


    

    
    printf("§§§§ le fichier est pret §§§§\n");
    return 0;
}