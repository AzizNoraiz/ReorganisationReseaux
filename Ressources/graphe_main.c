#include "Reseau.h"
#include "Chaine.h"
#include "SVGwriter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "graphe.h"

int main(){

    FILE *f=fopen("00014_burma.cha","r");
    if (f == NULL) {
    perror("Erreur lors de l'ouverture du fichier");
    return 1; // Quitte le programme avec un code d'erreur
}
    
    Chaines* c=lectureChaines(f);
    
    Reseau* r=reconstitueReseauListe(c);

    if(reorganiseReseau(r)==1){
        printf("Nombre maximal de fibres par cable est respecter \n");
    }
    else {
        printf("Nombre maximal de fibres par cable est non repecter \n");
    }
    fclose(f);
    free_Reseau(r);
    free_chaine(c);
    return 0;
   
}