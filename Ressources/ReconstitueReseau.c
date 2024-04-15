#include "Reseau.h"
#include "Chaine.h"
#include "SVGwriter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main(int argc, char **argv){
    if(argc!=1){
        return 0;
    }
    FILE *f=fopen("00014_burma.cha","r");

    Chaines* c=lectureChaines(f);

    Reseau* r=reconstitueReseauListe(c);

    afficheReseauSVG(r, "orange");

    printf("le nombre de liaisons : %d \n",nbLiaisons(r));
    printf("le nombre de commodites : %d \n",nbCommodites(r));
    FILE* test=fopen("test.res","w");
    ecrireReseau(r, test);


    fclose(f);
    fclose(test);

    return 0;
}