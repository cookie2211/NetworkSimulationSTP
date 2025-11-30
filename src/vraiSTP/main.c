#include <stdio.h>
#include "initgraphe.h"
#include "algos.h"
#include "affichage.h"
#include <time.h>

//: int a = 0b xxxxx ==> affiche xxxxxx en binaire

// gcc -Wall -Wextra -o test test.c
int main()
{
    // FAIRE GAFFE CAR SI C TROP RAPIDE SRAND VA PAS ETRE CONTENT, A INIT 1 SEULE FOIS ET AU DEBUT DU PROGRAMME
    // int b = 0b0101; -> entier en binaire, jsp si ça sera utile
    // printf("%d\n", b);
    printf("truc2");
    reseau_local r;
    init_reseau(&r);
    charger_reseau_depuis_fichier("glandu.txt", &r);
    afficher(&r);

    /*TrameEthernet trame;
    trame_BPDU(&trame, r.equipements[0].switchh.mac,
               r.equipements[0].switchh.priorité,
               0, &r.equipements[0].switchh);
    recevoir_trameBPDU(&r, &r.equipements[1].switchh, &trame, 0);
*/
    lancer_STP(&r);
    afficher(&r);
    deinit_reseau(&r);
    return 0;
}
