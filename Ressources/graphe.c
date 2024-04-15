#include "graphe.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// La fonction vérifie si l'arête existe déjà
Arete* verif_graphe(Graphe* G, int u, int v) {
    if (G->T_som[u] == NULL) {
        return NULL;
    }
    Cellule_arete* tmpu = G->T_som[u]->L_voisin;
    while (tmpu) {
        Arete *a = tmpu->a;
        if (((a->u == u) && (a->v == v)) || ((a->u == v) && (a->v == u))) {
            return a;
        }
        tmpu = tmpu->suiv;
    }

    if (G->T_som[v] == NULL) {
        return NULL;
    }
    Cellule_arete* tmpv = G->T_som[v]->L_voisin;
    while (tmpv) {
        Arete *a = tmpv->a;
        if (((a->u == u) && (a->v == v)) || ((a->u == v) && (a->v == u))) {
            return a;
        }
        tmpv = tmpv->suiv;
    }

    return NULL;
}

// Fonction de création d'un graphe à partir d'un réseau
Graphe* creerGraphe(Reseau* r) {
    // Allouer l'espace mémoire pour le graphe
    Graphe* G = (Graphe*)malloc(sizeof(Graphe));
    if (G == NULL) {
        return NULL;
    }

    G->nbsom = r->nbNoeuds;
    G->gamma = r->gamma;
    G->nbcommod = nbCommodites(r);

    // Allouer la table des sommets et l'initialiser à NULL
    G->T_som = malloc((G->nbsom + 1) * sizeof(Sommet));
    if (G->T_som == NULL) {
        free(G);
        return NULL;
    }
    memset(G->T_som, 0, (G->nbsom + 1) * sizeof(Sommet));//Pour initialiser les élements du tableau a 0

    // Initialisation de la table des sommets et création des arêtes
    CellNoeud* tmp = r->noeuds;
    while (tmp) {
        Noeud* tmp_n = tmp->nd;
        Sommet* new = (Sommet*)malloc(sizeof(Sommet));
        if (new == NULL) {
            free_graphe(G);
            return NULL;
        }
        new->num = tmp_n->num;
        new->x = tmp_n->x;
        new->y = tmp_n->y;
        new->L_voisin = NULL;

        G->T_som[new->num] = new;
        // Création de la liste des voisins
        CellNoeud* tmp_voi = tmp_n->voisins;
        while (tmp_voi) {
            Cellule_arete* new_a = (Cellule_arete*)malloc(sizeof(Cellule_arete));
            if (new_a == NULL) {
                free_graphe(G);
                return NULL;
            }
            // Vérification de l'existence de l'arête
            Arete* a = verif_graphe(G, tmp_n->num, tmp_voi->nd->num);
            if (a == NULL) {
                a = (Arete*)malloc(sizeof(Arete));
                if (a == NULL) {
                    free_graphe(G);
                    return NULL;
                }
                a->u = tmp_n->num;
                a->v = tmp_voi->nd->num;
            }
            new_a->a = a;
            new_a->suiv = new->L_voisin;
            new->L_voisin = new_a;
            tmp_voi = tmp_voi->suiv;
        }
        tmp = tmp->suiv;
    }

    // Allouer la table des commodités
    G->T_commod = malloc(G->nbcommod * sizeof(Commod));
    if (G->T_commod == NULL) {
        free_graphe(G);
        return NULL;
    }

    // Remplissage de la table des commodités
    CellCommodite* tmp_c = r->commodites;
    int i = 0;
    while (tmp_c) {
        G->T_commod[i].e1 = tmp_c->extrA->num;
        G->T_commod[i].e2 = tmp_c->extrB->num;
        i = i + 1;
        tmp_c = tmp_c->suiv;
    }

    return G;
}

//Fct qui retourne le plus petit nombre d'arète entre deux sommet u et v.
int plus_petit_nombre_arete(Graphe* graphe, int u, int v) {
    int nb_arete = 0;
    int* visit = (int*)malloc(graphe->nbsom * sizeof(int)); // Allouer exactement la taille nécessaire
    if (visit == NULL) {
        return -1;
    }

    for (int i = 0; i < graphe->nbsom; i++) {
        visit[i] = 0; // Initialiser tous les sommets comme non visités
    }

    S_file f;
    Init_file(&f);
    enfile(&f, u);
    visit[u] = 1;

    // Parcours en largeur pour trouver le chemin le plus court
    while (!estFileVide(&f)) {
        int taille_file = fileSize(&f);
        // On détermine la plus petite chaîne entre les sommets u et v
        for (int i = 0; i < taille_file; i++) {
            int sommet = defile(&f);
            if (sommet == v) {
                free(visit);
                return nb_arete; // On retourne la longueur de la plus petite chaîne trouvée
            }
            // Liste des adjacents au sommet
            Cellule_arete* adjacent = graphe->T_som[sommet]->L_voisin;
            while (adjacent != NULL) {
                int voisin;
                if (sommet != adjacent->a->v) {
                    voisin = adjacent->a->v;
                } else {
                    voisin = adjacent->a->u;
                }
                if (visit[voisin] == 0) { // Sommet jamais visité
                    visit[voisin] = 1;
                    enfile(&f, voisin);
                }
                adjacent = adjacent->suiv;
            }
        }
        nb_arete++; // On incrémente à chaque niveau
    }
    free(visit);
    return -1; // Aucun chemin trouvé
}

// Fonction qui donne le plus court chemin entre deux sommets u et v
ListeEntier* chemin_de_u_a_v(Graphe* graphe, int u, int v) {
    int nb_sommets = graphe->nbsom;
    int* parent = (int*)malloc(nb_sommets * sizeof(int));
    if (parent == NULL) {
        return NULL;
    }
    for (int i = 0; i < nb_sommets; i++) {
        parent[i] = -1; // Initialisation à -1 pour indiquer qu'il n'y a pas de parent
    }

    S_file f;
    Init_file(&f);
    enfile(&f, u);
    parent[u] = u; // Le parent de u est lui-même

    while (!estFileVide(&f)) {
        int sommet = defile(&f);
        if (sommet == v) {
            ListeEntier* chemin = creerListeEntier();
            if (chemin == NULL) {
                free(parent);
                return NULL;
            }
            // Reconstruire le chemin de u à v
            while (sommet != u) {
                ajouterEnTete(chemin, sommet);
                sommet = parent[sommet];
            }
            ajouterEnTete(chemin, u); // Ajouter u à la liste
            free(parent);
            return chemin;
        }

        // Liste des adjacents au sommet
        Cellule_arete* adjacent = graphe->T_som[sommet]->L_voisin;
        while (adjacent != NULL) {
            int voisin;
            if (sommet != adjacent->a->v)
                voisin = adjacent->a->v;
            else
                voisin = adjacent->a->u;

            if (parent[voisin] == -1) { // Sommet non visité
                parent[voisin] = sommet;
                enfile(&f, voisin);
            }
            adjacent = adjacent->suiv;
        }
    }
    free(parent);
    return NULL; // Pas de chemin trouvé
}

// Fonction qui retourne 1 si pour toute arête du graphe, le nombre d'arêtes entre deux sommets est inférieur à gamma, sinon retourne 0
int reorganiseReseau(Reseau* r) {
    Graphe* graphe = creerGraphe(r);
    if (graphe == NULL) {
        return 0; // Échec de la création du graphe
    }
    int nb_noeud = graphe->nbsom;
    int gamma = graphe->gamma;

    // Allocation de la matrice
    int** matrice = (int**)malloc((nb_noeud + 1) * sizeof(int*));
    if (matrice == NULL) {
        free_graphe(graphe);
        return 0; // Échec de l'allocation mémoire
    }
    for (int i = 1; i <= nb_noeud; i++) {
        matrice[i] = (int*)malloc((nb_noeud + 1) * sizeof(int));
        if (matrice[i] == NULL) {
            // Si l'allocation échoue, libérer la mémoire déjà allouée et retourner 0
            for (int j = 1; j < i; j++) {
                free(matrice[j]);
            }
            free(matrice);
            free_graphe(graphe);
            return 0;
        }
        // Initialisation de la ligne de la matrice
        for (int j = 1; j <= nb_noeud; j++) {
            matrice[i][j] = 0;
        }
    }

    // Stockage des chemins entre les commodités
    ListeEntier** tab_ch = (ListeEntier**)malloc(graphe->nbcommod * sizeof(ListeEntier));
    if (tab_ch == NULL) {
        free_graphe(graphe);
        return 0; // Échec de l'allocation mémoire
    }
    for (int i = 0; i < graphe->nbcommod; i++) {
        tab_ch[i] = chemin_de_u_a_v(graphe, graphe->T_commod[i].e1, graphe->T_commod[i].e2);
    }

    // Parcours du tableau de chemins pour mettre à jour la matrice
    for (int i = 0; i < graphe->nbcommod; i++) {
        if (tab_ch[i] != NULL) {
            CelluleEntier* tmp_ch = tab_ch[i]->tete;
            while (tmp_ch->suiv) {
                matrice[tmp_ch->val][tmp_ch->suiv->val]+=1;
                matrice[tmp_ch->suiv->val][tmp_ch->val]+=1;
                tmp_ch = tmp_ch->suiv;
            }
        }
    }

    // Vérification de la matrice
    for (int i = 1; i < nb_noeud; i++) {
        for (int j = 1; j < nb_noeud; j++) {
            if (matrice[i][j] > gamma+1) {
                free_graphe(graphe);
                for (int k = 0; k < graphe->nbcommod; k++) {
                    if (tab_ch[k] != NULL) {
                        detruireListeEntier(tab_ch[k]);
                    }
                }
                free(tab_ch);
                return 0; // false
            }
        }
    }

    free_graphe(graphe);
    for (int k = 0; k < graphe->nbcommod; k++) {
        if (tab_ch[k] != NULL) {
           detruireListeEntier(tab_ch[k]);
        }
    }
    free(tab_ch);
    return 1; // true
}

void free_graphe(Graphe* G) {
    free(G->T_commod);
    for (int i = 1; i <= G->nbsom; i++) {
        Cellule_arete* tmp = G->T_som[i]->L_voisin;
        while (tmp) {
            Cellule_arete* tmp1 = tmp->suiv;
            free(tmp);
            tmp = tmp1;
        }
        free(G->T_som[i]);
    }
    free(G->T_som);
    free(G);
}
