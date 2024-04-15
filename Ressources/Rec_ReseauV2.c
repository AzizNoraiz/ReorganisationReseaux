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

    FILE *f=fopen("test_generation.cha","w");

    Chaines* c =generationAleatoire(5,5,5000,5000);

    ecrireChaines(c, f);

    fclose(f);
    free_chaine(c);

    return 0;
}