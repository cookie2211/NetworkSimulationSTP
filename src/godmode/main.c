#include <stdio.h>
#include "initgraphe.h"
#include "algos.h"
#include "affichage.h"
#include <time.h>

//: int a = 0b xxxxx ==> affiche xxxxxx en binaire

// gcc -Wall -Wextra -o test test.c
int main()
{
    srand(time(NULL));
    // FAIRE GAFFE CAR SI C TROP RAPIDE SRAND VA PAS ETRE CONTENT, A INIT 1 SEULE FOIS ET AU DEBUT DU PROGRAMME
    // int b = 0b0101; -> entier en binaire, jsp si ça sera utile
    // printf("%d\n", b);
    reseau_local r;
    init_reseau(&r);
    charger_reseau_depuis_fichier("boucle.txt", &r);
    afficher(&r);
    lancer_STP(&r);
    afficher(&r);
    deinit_reseau(&r);
    return 0;
}
