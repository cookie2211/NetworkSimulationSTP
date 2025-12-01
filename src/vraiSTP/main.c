#include <stdio.h>
#include "./algos/algos.h"
#include "./algos/initgraphe.h"
#include "./algos/affichage.h"
#include <time.h>

//: int a = 0b xxxxx ==> affiche xxxxxx en binaire

// gcc -Wall -Wextra -o test test.c
int main(int argc, char *argv[])
{
    // FAIRE GAFFE CAR SI C TROP RAPIDE SRAND VA PAS ETRE CONTENT, A INIT 1 SEULE FOIS ET AU DEBUT DU PROGRAMME
    // int b = 0b0101; -> entier en binaire, jsp si ça sera utile
    // printf("%d\n", b);
    if (argc != 2){
        perror("vous devez écrire la commande sous cette forme : ./bin/STP ./fichiers_reseau/fichier.txt\n");
        return EXIT_FAILURE;
    }
    reseau_local r;
    init_reseau(&r);
    if (charger_reseau_depuis_fichier(argv[1], &r) == -1){
        perror("Erreur ouverture fichier");
        return EXIT_FAILURE;
    }
    afficher(&r);

    lancer_STP(&r);
    afficher(&r);
    deinit_reseau(&r);
    return 0;
}
