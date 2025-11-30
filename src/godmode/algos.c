#include "initgraphe.h"
#include "affichage.h"
#include "algos.h"
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <string.h>

//--- MAC ---
int comparer_mac(const MAC *a, const MAC *b)
{
    for (int i = 0; i < 6; i++)
    {
        if (a->bytes[i] < b->bytes[i])
            return -1;
        if (a->bytes[i] > b->bytes[i])
            return 1;
    }
    return 0;
}

//--- STP principal ---
void lancer_STP(reseau_local *r)
{
    if (r->ordre == 0 || r->nb_câble == 0)
    {
        printf("Erreur : réseau vide ou sans câbles.\n");
        return;
    }

    int index_racine = -1;
    for (size_t i = 0; i < r->ordre; i++)
    {
        if (r->equipements[i].type != SWITCH)
            continue;

        if (index_racine == -1 ||
            r->equipements[i].switchh.priorité < r->equipements[index_racine].switchh.priorité ||
            (r->equipements[i].switchh.priorité == r->equipements[index_racine].switchh.priorité &&
             comparer_mac(&r->equipements[i].switchh.mac, &r->equipements[index_racine].switchh.mac) < 0))
        {
            index_racine = i;
        }
    }

    if (index_racine == -1)
    {
        printf("Aucun switch trouvé dans le réseau.\n");
        return;
    }

    double cout_du_chemin[r->nb_câble];
    double distance_autre_switch[r->ordre];
    for (size_t i = 0; i < r->nb_câble; i++)
    {
        cout_du_chemin[i] = r->cable[i].poids_lien;
    }

    dijkstra_pour_STP(r, index_racine, cout_du_chemin, distance_autre_switch);

    prim_pour_STP(r, index_racine);
}

size_t sommets_adjacents(reseau_local const *reso, size_t s, size_t sa[])
{
    size_t compte_aretes = 0;

    if (s >= ordre(reso))
    {
        printf("L'appareil n'existe pas dans ce réseau.");
        return 0;
    }

    for (size_t i = 0; i < reso->nb_câble; i++)
    {
        cable a = reso->cable[i];
        if (a.eq1 == s)
        {
            size_t adj = a.eq2;
            sa[compte_aretes] = adj;
            compte_aretes++;
        }
        else if (a.eq2 == s)
        {
            size_t adj = a.eq1;
            sa[compte_aretes] = adj;
            compte_aretes++;
        }
    }

    return compte_aretes;
}

size_t index_cable(reseau_local const *reso, cable c)
{
    for (size_t i = 0; i < reso->nb_câble; i++)
    {
        if (((c.eq1 == reso->cable[i].eq1) && (c.eq2 == reso->cable[i].eq2)) ||
            ((c.eq2 == reso->cable[i].eq1) && (c.eq1 == reso->cable[i].eq2)))
        {
            return i;
        }
    }
    return (size_t)-1;
}

cable swap_sens_cable(cable c)
{
    size_t temp;
    temp = c.eq1;
    c.eq1 = c.eq2;
    c.eq2 = temp;
    return c;
}

//--- Prim STP ---
reseau_local *prim_pour_STP(reseau_local *reso, size_t racine)
{
    size_t o = ordre(reso);
    bool inclus[o];
    double poids_min[o];
    size_t parent[o];

    for (size_t i = 0; i < o; i++)
    {
        inclus[i] = false;
        poids_min[i] = DBL_MAX;
        parent[i] = UNKNOWN_INDEX;
    }

    poids_min[racine] = 0;

    for (size_t i = 0; i < o - 1; i++)
    {
        double min = DBL_MAX;
        size_t u = UNKNOWN_INDEX;

        for (size_t j = 0; j < o; j++)
        {
            if (!inclus[j] && poids_min[j] < min)
            {
                min = poids_min[j];
                u = j;
            }
        }

        if (u == (size_t)-1)
            break;
        inclus[u] = true;

        size_t voisins[1024];
        size_t nb_voisins = sommets_adjacents(reso, u, voisins);

        for (size_t k = 0; k < nb_voisins; k++)
        {
            size_t v = voisins[k];
            cable temp = {u, v, 0};
            size_t idx = index_cable(reso, temp);
            if (idx == (size_t)-1)
                continue;

            int poids = reso->cable[idx].poids_lien;
            if (!inclus[v] && poids < poids_min[v])
            {
                poids_min[v] = poids;
                parent[v] = u;
            }
        }
    }

    // Tout bloquer
    for (size_t i = 0; i < o; i++)
    {
        Equipement *eq = &reso->equipements[i];
        if (eq->type == SWITCH)
        {
            switch_ *sw = &eq->switchh;
            for (size_t j = 0; j < sw->taille_tabdecomm; j++)
            {
                if (sw->tabdecomm[j].statut == 'S')
                {
                    sw->tabdecomm[j].statut = 'B';
                }
            }
        }
    }

    // Activer les bons liens
    for (size_t v = 0; v < o; v++)
    {
        if (v == racine || parent[v] == (size_t)-1)
            continue;

        Equipement *eq_u = &reso->equipements[parent[v]];
        Equipement *eq_v = &reso->equipements[v];
        if (eq_u->type == SWITCH && eq_v->type == SWITCH)
        {
            switch_ *sw_u = &eq_u->switchh;
            switch_ *sw_v = &eq_v->switchh;
            int port_u = trouver_port_vers_mac(sw_u, &sw_v->mac);
            int port_v = trouver_port_vers_mac(sw_v, &sw_u->mac);
            if (port_u != -1)
                sw_u->tabdecomm[port_u].statut = 'D';
            if (port_v != -1)
                sw_v->tabdecomm[port_v].statut = 'R';
        }
    }

    return reso;
}

reseau_local *dijkstra_pour_STP(reseau_local *reso, size_t machine, double const *cout_du_chemin, double *distance_autre_switch)
{

    size_t nb_fixes = 0;

    size_t o = ordre(reso);

    //& il faut un moyen de stocker cmt on arrive à chaque sommet --> precedent[]
    double precedent[o]; //~ garde chemin le + court

    bool fixe[o];

    for (size_t i = 0; i < o; i++)
    {
        fixe[i] = false;
        distance_autre_switch[i] = DBL_MAX;
        precedent[i] = DBL_MAX;
    }

    distance_autre_switch[machine] = 0;

    while (nb_fixes < o)
    {
        double min = DBL_MAX;
        size_t u = UNKNOWN_INDEX;
        for (size_t i = 0; i < o; i++)
        {
            if (!fixe[i] && distance_autre_switch[i] < min)
            {
                min = distance_autre_switch[i];
                u = i;
            }
        }
        if (u == UNKNOWN_INDEX)
        {
            break; //~ on sort du while si u n'a pas changé, parce que bah ça sert à rien de rester ça veut dire y'a pu de trucs genre
        }
        fixe[u] = true; //~ on a check le sommet
        size_t sa[1024];
        size_t nb_sa = sommets_adjacents(reso, u, sa);

        for (size_t i = 0; i < nb_sa; i++)
        {
            size_t v = sa[i];
            size_t idx = index_cable(reso, (cable){u, v, 0});
            if (idx == UNKNOWN_INDEX)
                continue;
            double dist = distance_autre_switch[u] + cout_du_chemin[idx];
            if (dist < distance_autre_switch[sa[i]])
            {
                distance_autre_switch[sa[i]] = dist;
                precedent[v] = u;
            }
        }
        nb_fixes++;
    }

    //& on garde les + courts chemins
    for (size_t i = 0; i < o; i++)
    {
        Equipement *eq = &reso->equipements[i];
        if (eq->type == SWITCH)
        {
            switch_ *sw = &eq->switchh;
            for (size_t j = 0; j < sw->taille_tabdecomm; j++)
            {
                if (sw->tabdecomm[j].statut == ' ')
                {
                    sw->tabdecomm[j].statut = 'S'; //~ step intermédiaire avant de renommer correctement en B, D ou R
                }
            }
        }
    }

    return reso;
}

int trouver_port_vers_mac(switch_ *sw, MAC *mac_voisin)
{
    for (size_t i = 0; i < sw->taille_tabdecomm; i++)
    {
        if (comparer_mac(&sw->tabdecomm[i].mac, mac_voisin) == 0)
            return i;
    }
    return -1;
}