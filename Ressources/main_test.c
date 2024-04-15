#include "Reseau.h"
#include "Chaine.h"
#include "Hachage.c"
#include "ArbreQuat.c"
#include "SVGwriter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "graphe.h"

void menu() {
    printf("Menu :\n");
    printf("0 - Sortie du programme\n");
    printf("1 - choisir une base cha pour tester \n");
    printf("2 - afficher chaine format AVG\n");
    printf("3 - Reconstitution Reseau\n");
    printf("4 - affichier Reseau format SVG\n");
    printf("5 - Reorganise reseau\n");

    printf("\nChoisissez une action : ");
}

int main() {
    Chaines* c=NULL;
    Reseau* r=NULL;
    int choix = -1;
    char buffer[10]; // Déplacer le buffer à l'extérieur de la boucle pour éviter une allocation répétée
    while (choix != 0) {
        menu();
        scanf("%d", &choix);
        getchar(); // Pour absorber le caractère de nouvelle ligne restant dans le tampon d'entrée

        switch (choix) {
            case 0:
                printf("Sortie du programme.\n");
                break;
            case 1:
                printf("choisir une base de test :\n");
                printf("-1- 00014_burma.cha\n");
                printf("-2- 07397_pla.cha\n");
                printf("-3- 05000_USA-road-d-NY.cha\n");
                printf("-4- generation aléatoire d'une chaine de 10*10\n");
                
                int base;
                scanf("%d", &base);
                getchar(); // Pour absorber le caractère de nouvelle ligne restant dans le tampon d'entrée

                switch (base) {
                    case 1:
                        FILE *f1=fopen("00014_burma.cha","r");
                        c=lectureChaines(f1);
                        fclose(f1);
                        printf("chaine cree\n");
                    break;
                    case 2:
                        FILE *f2=fopen("07397_pla.cha","r");
                        c=lectureChaines(f2);
                        fclose(f2);
                        printf("chaine cree\n");
                    break;
                    case 3:
                        FILE *f3=fopen("07397_pla.cha","r");
                        c=lectureChaines(f3);
                        fclose(f3);
                        printf("chaine cree\n");
                    break;
                    case 4:
                        c =generationAleatoire(10,10,200,200);
                        printf("chaine cree\n");
                    break;
                    default:
                        printf("Choix invalide.\n");
            
                }   
                break;
            case 2:
                afficheChainesSVG(c, "test_chaine");
                printf("le nom de fichier html est test_chaine.html\n");
                break;
            case 3:
                int base2=-1;
                printf("choisir la structure pour Reconstituee le Reseau :\n");
                printf("-1- LISTE CHAINE \n");
                printf("-2- TABLE DE HACHAGE\n");
                printf("-3- ARBRE QUATERNAIRE\n");
                

                fgets(buffer, sizeof(buffer), stdin);
                base2 = atoi(buffer);

                switch (base2) {
                    case 1:
                        r=reconstitueReseauListe(c);
                        printf("Reseau cree\n");
                    break;
                    case 2:
                        printf("quelle est la longueur de table de hachage que vous souhaitez\n");
                        int m =0;
                        scanf("%d", &m);
                        getchar(); // Pour absorber le caractère de nouvelle ligne restant dans le tampon d'entrée
                        r=reconstitueReseauHachage(c,m);
                        printf("Reseau cree\n");
                    break;
                    case 3:
                       reconstitueReseauArbre(c);
                       printf("Reseau cree\n");
                    break;
                    default:
                        printf("Choix invalide.\n");
                }  
                
            break;
            case 4:
                afficheReseauSVG(r, "test_Reseau");
                printf("le nom de fichier html est test_Reseau.html\n");
            break;

            case 5:
                if(reorganiseReseau(r)==1){
                    printf("Nombre maximal de fibres par cable est respecter \n");
                    }
                else { 
                     printf("Nombre maximal de fibres par cable est non repecter \n");
                    }   
            break;

            default:
                printf("Choix invalide.\n");
        }
    }
    if (r!=NULL){
    free_Reseau(r);
    }
    if (c!=NULL){
    free_chaine(c);
    }

    printf("free de chaines et reseau\n");
    return 0;
}
