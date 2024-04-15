printf("Hello");

Vous trouverez dans le dossier main_project:
    un dossier Ressources:
        1-pour compiler if faut utiliser la commande "make"

        2-pour tester les fonctions de Chaine.c (le main dans ChaineMain.c ) sur (la base initiale)
                if faut utiliser la commande "./main"

        3-pour tester les fonctions de Reseau.c (le main dans ReconstitueReseau.c ) sur (la base initiale)
                if faut utiliser la commande "./main_reseau"

        4-pour tester les fonction de ReconstitueReseau(liste chaine , tableaux de Hachage ) (le main dans Rec_ReseauV1.c)
                sur (la base initiale)
                if faut utiliser la commande "./Rec_ReseauV1"
                res : le temp d'execution de ReconstitueReseau pour chaque structure 

        5-pour tester les fonction generationAleatoire (le main dans Rec_ReseauV2.c)  (vous pouvez modifier le les parametre )
                if faut utiliser la commande "./Rec_ReseauV2"
                res: la chaine vas etre ecrite dans "test_generation.cha"

        6-pour tester les fonction ReconstitueReseau (liste chaine , tableaux de Hachage )(le main dans Rec_ReseauV3.c)
                if faut utiliser la commande "./Rec_ReseauV3"
                sa vas cree les fichiers de temp d'execution pour chaque structure:
                Liste chainee:
                            res: graphe_LC.txt
                               pour affichier le graphe de temp d'evolution de temp on fonction de nombre de chaine
                               commande: "gnuplot -p < cmd_grphLC.txt"    
                Table de Hachage:
                            res: Graphe_HACHAGE.txt 
                Arbre quaternaire:
                            res: graphe_ABR.txt 
                pour affichier les resultat de deux graphe (hachage de 100 a 10000)pour bien voir le resultat et arbre
                              commande: "gnuplot -p < cmd_grapheSTRUCT.txt" 
 
        7-pour tester les fonction reorganiseReseau (le main dans graphe_main.c)  (la base initiale )
                if faut utiliser la commande "./graphe_main"

        8-pour mieux voir un peut de tous on cree un main avec un menu où vous pouvez choisir les bases de donnee de teste 
                cmd: ./main_test
      !!!!!!!!!! assurer bien de cree la chaine avant le Reseau et de cree Reseau avant reorganiseResau !!!!!!!!!!!!
      les .html sont nommers test_chaine.html et test_Reseau.html
        
        
    

printf("ENJOY"); 


