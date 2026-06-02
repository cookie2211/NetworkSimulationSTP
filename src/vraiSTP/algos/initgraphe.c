#include "initgraphe.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

void string_to_mac(const char *str, MAC *mac)
{
    sscanf(str, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &mac->bytes[0], &mac->bytes[1], &mac->bytes[2],
           &mac->bytes[3], &mac->bytes[4], &mac->bytes[5]);
}

void string_to_ipv4(const char *str, IPV4 *ip)
{
    sscanf(str, "%hhu.%hhu.%hhu.%hhu",
           &ip->bytes[0], &ip->bytes[1], &ip->bytes[2], &ip->bytes[3]);
}

void charger_reseau_depuis_fichier(const char *nom_fichier, reseau_local *r)
{
    FILE *f = fopen(nom_fichier, "r");
    size_t nb_equipements, nb_cables;
    fscanf(f, "%zu %zu\n", &nb_equipements, &nb_cables);

    char ligne[256];
    for (size_t i = 0; i < nb_equipements; i++)
    {
        fgets(ligne, sizeof(ligne), f);

        int type;
        char champ1[32], champ2[32], champ3[32]; // MAC, IP ou ports/prio

        // On découpe selon le type d'équipement
        sscanf(ligne, "%d;%[^;];%[^;];%[^;\n]", &type, champ1, champ2, champ3);

        if (type == 1)
        { // Station
            station_ s;
            string_to_mac(champ1, &s.mac);
            string_to_ipv4(champ2, &s.ipv4);
            Equipement e = {.type = STATION, .station = s};
            ajouter_equipement(r, e);
        }
        else if (type == 2)
        { // Switch
            switch_ sw;
            string_to_mac(champ1, &sw.mac);
            sw.nombredeports = atoi(champ2);
            sw.priorité = atoi(champ3);
            sw.taille_tabdecomm = 0;
            sw.capacite_tabdecomm = 8;
            sw.tabdecomm = malloc(sw.capacite_tabdecomm * sizeof(table_de_commutation_));
            memset(sw.tabdecomm, 0, sw.capacite_tabdecomm * sizeof(table_de_commutation_));
            sw.switchracine = sw.mac;
            if (sw.tabdecomm == NULL)
            {
                printf("%s", "Attention chef, ça a merdé ici");
            }

            Equipement e = {.type = SWITCH, .switchh = sw};
            ajouter_equipement(r, e);
        }
    }

    // Lecture des câbles
    for (size_t i = 0; i < nb_cables; i++)
    {
        fgets(ligne, sizeof(ligne), f);
        int eq1, eq2, poids;
        sscanf(ligne, "%d;%d;%d", &eq1, &eq2, &poids);

        cable c = {eq1, eq2, poids};
        add_cable(r, c);
    }

    fclose(f);
}

void init_reseau(reseau_local *r)
{
    // typedef struct reseau_local
    //{
    // size_t ordre;
    // size_t equipement_capacite;
    // Equipement *equipements;
    // size_t nb_câble;
    // size_t cable_capacite;
    // cable *cable;
    // } reseau_local;

    r->ordre = 0;
    r->equipement_capacite = 8;
    r->equipements = malloc(r->equipement_capacite * sizeof(Equipement));
    if (r->equipements == NULL)
    {
        printf("%s", "Attention chef, ça a merdé ici");
    }
    r->nb_câble = 0;
    r->cable_capacite = 8;
    r->cable = malloc(r->cable_capacite * sizeof(cable));
    if (r->cable == NULL)
    {
        printf("%s", "Attention chef, ça a merdé ici");
    }
}

size_t ordre(reseau_local const *r)
{
    return r->ordre;
}

void deinit_reseau(reseau_local *r)
{
    // libère la mémoire qui avait été allouée dans la fonction init_reseau
    // réinitialise les champs internes du reseau r
    for(size_t i = 0; i < r->ordre; i++)
    {
        if(r->equipements[i].type == SWITCH)
        {
            free(r->equipements[i].switchh.tabdecomm);
            r->equipements[i].switchh.tabdecomm = NULL;
        }
    }
    free(r->equipements);
    free(r->cable);
    r->equipements = NULL;
    r->cable = NULL;
    r->ordre = 0;
    r->equipement_capacite = 0;
    r->nb_câble = 0;
    r->cable_capacite = 0;
}

void ajouter_equipement(reseau_local *r, Equipement e)
{
    // Vérification de la capacité
    if (r->ordre >= r->equipement_capacite)
    {
        r->equipement_capacite *= 2;
        Equipement *temp = realloc(r->equipements, (r->equipement_capacite) * sizeof(Equipement));
        if (temp == NULL)
        {
            printf("erreur du realloc");
            exit(1);
        }
        r->equipements = temp;
    }
    // Ajout dans le tableau
    r->equipements[r->ordre] = e;
    r->ordre += 1;
}

bool existe_cable(reseau_local const *r, cable c)
{
    // retourne true si l'arête a est contenue dans le réseau, false sinon

    for (size_t i = 0; i < r->nb_câble; i++)
    {
        if (((r->cable[i].eq1) == c.eq1) && ((r->cable[i].eq2) == c.eq2))
        {
            return true;
        }
    }
    return false;
}

bool add_cable(reseau_local *r, cable c)
{
    // l'arête a n'est ajoutée que si les conditions suivantes sont remplies :
    //  - les sommets s1 et s2 de a existent dans g
    //  - les sommets s1 et s2 de a sont distincts
    //  - l'arête a n'existe pas dans g

    // /!\ si la capacité actuelle du tableau d'arêtes n'est pas suffisante, il faut le réallouer.

    // retourne true si l'arête a bien été ajoutée, false sinon
    if (r->ordre <= c.eq1 || r->ordre <= c.eq2)
    {
        return false;
    }
    else if (c.eq1 == c.eq2)
    {
        return false;
    }
    else if (existe_cable(r, c))
    {
        return false;
    }
    else
    {
        if (r->nb_câble >= r->cable_capacite)
        {
            r->cable_capacite *= 2;
            cable *temp = realloc(r->cable, (r->cable_capacite) * sizeof(cable));
            if (temp == NULL)
            {
                printf("erreur du realloc");
                exit(1);
            }
            r->cable = temp;
        }
        if (r->equipements[c.eq1].type == SWITCH && r->equipements[c.eq2].type == SWITCH)
        {
            switch_ *sw1 = &r->equipements[c.eq1].switchh;
            switch_ *sw2 = &r->equipements[c.eq2].switchh;

            // Vérification de la capacité
            if (sw1->taille_tabdecomm >= sw1->capacite_tabdecomm)
            {
                size_t ancienne_capacite = sw1->capacite_tabdecomm;

                sw1->capacite_tabdecomm *= 2;

                table_de_commutation_ *temp = realloc(sw1->tabdecomm, (sw1->capacite_tabdecomm) * sizeof(table_de_commutation_));

                sw1->tabdecomm = temp;

                memset(
                    &sw1->tabdecomm[ancienne_capacite],
                    0,
                    (sw1->capacite_tabdecomm - ancienne_capacite)
                        * sizeof(table_de_commutation_)
                );
                if (temp == NULL)
                {
                    printf("erreur du realloc");
                    exit(1);
                }
                sw1->tabdecomm = temp;
            }

            if (sw2->taille_tabdecomm >= sw2->capacite_tabdecomm)
            {
                size_t ancienne_capacite = sw2->capacite_tabdecomm;

                sw2->capacite_tabdecomm *= 2;

                table_de_commutation_ *temp = realloc(sw2->tabdecomm, (sw2->capacite_tabdecomm) * sizeof(table_de_commutation_));

                sw2->tabdecomm = temp;

                memset(
                    &sw2->tabdecomm[ancienne_capacite],
                    0,
                    (sw2->capacite_tabdecomm - ancienne_capacite)
                        * sizeof(table_de_commutation_)
                );
                
                if (temp == NULL)
                {
                    printf("erreur du realloc");
                    exit(1);
                }
                sw2->tabdecomm = temp;
            }

            for (size_t i = 0; i < sw1->nombredeports; i++)
            {
                if (sw1->tabdecomm[i].statut == 0)
                {
                    sw1->tabdecomm[i].interface_port = i;
                    sw1->tabdecomm[i].mac = sw2->mac; // MAC du voisin
                    sw1->tabdecomm[i].statut = ' ';
                    break;
                }
            }

            for (size_t i = 0; i < sw2->nombredeports; i++)
            {
                if (sw2->tabdecomm[i].statut == 0)
                {
                    sw2->tabdecomm[i].interface_port = i;
                    sw2->tabdecomm[i].mac = sw1->mac;
                    sw2->tabdecomm[i].statut = ' ';
                    break;
                }
            }
            sw1->taille_tabdecomm += 1;
            sw2->taille_tabdecomm += 1;
        }
        if (r->equipements[c.eq1].type == SWITCH && r->equipements[c.eq2].type == STATION)
        {
            switch_ *sw1 = &r->equipements[c.eq1].switchh;
            station_ *st2 = &r->equipements[c.eq2].station;

            // Vérification de la capacité
            if (sw1->taille_tabdecomm >= sw1->capacite_tabdecomm)
            {
                sw1->capacite_tabdecomm *= 2;
                table_de_commutation_ *temp = realloc(sw1->tabdecomm, (sw1->capacite_tabdecomm) * sizeof(table_de_commutation_));
                if (temp == NULL)
                {
                    printf("erreur du realloc");
                    exit(1);
                }
                sw1->tabdecomm = temp;
            }

            for (size_t i = 0; i < sw1->nombredeports; i++)
            {
                if (sw1->tabdecomm[i].statut == 0)
                {
                    sw1->tabdecomm[i].interface_port = i;
                    sw1->tabdecomm[i].mac = st2->mac; // MAC du voisin
                    sw1->tabdecomm[i].statut = 'D';
                    break;
                }
            }
            sw1->taille_tabdecomm += 1;
        }

        if (r->equipements[c.eq1].type == STATION && r->equipements[c.eq2].type == SWITCH)
        {
            station_ *st1 = &r->equipements[c.eq1].station;
            switch_ *sw2 = &r->equipements[c.eq2].switchh;

            // Vérification de la capacité
            if (sw2->taille_tabdecomm >= sw2->capacite_tabdecomm)
            {
                sw2->capacite_tabdecomm *= 2;
                table_de_commutation_ *temp = realloc(sw2->tabdecomm, (sw2->capacite_tabdecomm) * sizeof(table_de_commutation_));
                if (temp == NULL)
                {
                    printf("erreur du realloc");
                    exit(1);
                }
                sw2->tabdecomm = temp;
            }

            for (size_t i = 0; i < sw2->nombredeports; i++)
            {
                if (sw2->tabdecomm[i].statut == 0)
                {
                    sw2->tabdecomm[i].interface_port = i;
                    sw2->tabdecomm[i].mac = st1->mac;
                    sw2->tabdecomm[i].statut = 'D';
                    break;
                }
            }
            sw2->taille_tabdecomm += 1;
        }
    }

    r->cable[r->nb_câble] = c;
    r->nb_câble += 1;
    return true;
}

void mac_to_string(MAC *mac, char *buffer)
{
    sprintf(buffer, "%02X:%02X:%02X:%02X:%02X:%02X",
            mac->bytes[0], mac->bytes[1], mac->bytes[2], mac->bytes[3], mac->bytes[4], mac->bytes[5]);
}

void ipv4_to_string(IPV4 *ip, char *buffer)
{
    sprintf(buffer, "%u.%u.%u.%u",
            ip->bytes[0], ip->bytes[1], ip->bytes[2], ip->bytes[3]);
}
