#include <stdio.h>
#include "initgraphe.h"
#include "algos.h"
#include "affichage.h"
#include <time.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage : %s <fichier_reseau.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *f = fopen(argv[1], "r"); //fopen -> (nom_du_fichier, mode) mode "r" signifie read 

    if (f == NULL) // si le fichier existe pas
    {
        printf("Erreur : impossible d'ouvrir le fichier '%s'\n", argv[1]);
        return EXIT_FAILURE;
    }

    fclose(f);

    reseau_local r;
    init_reseau(&r);
    printf(argv[1]);
    charger_reseau_depuis_fichier(argv[1], &r);
    afficher(&r);
    lancer_STP(&r);
    afficher(&r);
    deinit_reseau(&r);
    return EXIT_SUCCESS;
}

//: int a = 0b xxxxx ==> affiche xxxxxx en binaire
// int b = 0b0101; -> entier en binaire, jsp si ça sera utile