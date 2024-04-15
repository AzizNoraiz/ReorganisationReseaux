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
     FILE *f=fopen("test_ARBRE.res","w");

 
    //tester la vitesse de Liste chainée 
    
        Reseau*r =NULL;
        Chaines* c =generationAleatoire(10,10,50,50);
        


        r=reconstitueReseauArbre(c);
        ecrireReseau(r,f);
        
        

        free_Reseau(r);
        free_chaine(c);
    
    fclose(f);
}