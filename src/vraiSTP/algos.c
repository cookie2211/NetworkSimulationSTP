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

    TrameEthernet trame;
    for (size_t i = 0; i < r->ordre; i++)
    {
        if (r->equipements[i].type == SWITCH)
        {
            switch_ *sw = &r->equipements[i].switchh;
            for (size_t j = 0; j < sw->taille_tabdecomm; j++)
            {
                trame_BPDU(&trame, sw->mac, sw->priorité, 0, sw->mac, sw->priorité);
                afficher_trame_pr_user(&trame);
                envoyer_trameBPDU(r, &trame, trouver_switch_par_mac(r, &sw->tabdecomm[j].mac));
            }
        }
    }

    for (size_t i = 0; i < r->ordre; i++)
    {
        if (r->equipements[i].type == SWITCH)
        {
            if (comparer_mac(&r->equipements[i].switchh.mac, &r->equipements[i].switchh.switchracine) == 0)
            {
                switch_ *sw = &r->equipements[i].switchh;
                for (size_t j = 0; j < sw->taille_tabdecomm; j++)
                {
                    trame_BPDU2(&trame, r->equipements[i].switchh.switchracine, 0, r->equipements[i].switchh.mac, 0);
                    envoyer_trameBPDU2(r, &trame, trouver_switch_par_mac(r, &sw->tabdecomm[j].mac));
                }
            }
        }
    }
    TrameEthernet trame4;
    for (size_t i = 0; i < r->ordre; i++)
    {
        if (r->equipements[i].type == SWITCH)
        {
            if (comparer_mac(&r->equipements[i].switchh.mac, &r->equipements[i].switchh.switchracine) == 0)
            {
                for (size_t j = 0; j < r->equipements[i].switchh.taille_tabdecomm; j++)
                {
                    trame_BPDU3(&trame4, r->equipements[i].switchh.mac);
                    envoyer_trameBPDU4(r, &trame4, trouver_switch_par_mac(r, &r->equipements[i].switchh.tabdecomm[j].mac));
                }
            }
        }
    }
    TrameEthernet trame5;
    for (size_t i = 0; i < r->ordre; i++)
    {
        if (r->equipements[i].type == SWITCH)
        {
            if (comparer_mac(&r->equipements[i].switchh.mac, &r->equipements[i].switchh.switchracine) == 0)
            {
                for (size_t j = 0; j < r->equipements[i].switchh.taille_tabdecomm; j++)
                {
                    trame_BPDU3(&trame5, r->equipements[i].switchh.mac);
                    envoyer_trameBPDU5(r, &trame5, trouver_switch_par_mac(r, &r->equipements[i].switchh.tabdecomm[j].mac));
                }
            }
        }
    }
}

//--- Trame BPDU ---
void trame_BPDU(TrameEthernet *trame, MAC macracine, int prioracine, size_t portracine, MAC emmetteur, int emmetteur_priorite)
{
    memset(trame->preambule, 0xAA, 7);
    trame->sfd = 0xAB;

    uint8_t stp_mac[6] = {0x01, 0x80, 0xC2, 0x00, 0x00, 0x00};
    memcpy(trame->destination.bytes, stp_mac, 6);
    trame->source = emmetteur;
    trame->type = 0x4242;

    BPDU bpdu = {
        macracine,
        prioracine,
        emmetteur,
        emmetteur_priorite,
        portracine};

    memcpy(&trame->data[0], &bpdu, sizeof(BPDU));
    trame->taille_data = sizeof(BPDU);
    trame->fcs = 0;
}

void envoyer_trameBPDU(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur)
{
    if (recepteur == NULL)
    {
        printf("\n");
        return;
    }

    int port = trouver_port_vers_mac(recepteur, &trame->source);
    if (port == -1)
    {
        printf("Port inconnu pour cette source.\n");
        return;
    }
    recevoir_trameBPDU(reso, recepteur, trame, port);
}

void recevoir_trameBPDU(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception)
{
    if (trame->type != 0x4242)
    {
        printf("Trame non BPDU reçue.\n");
        return;
    }

    const BPDU *bpdu = (const BPDU *)(trame->data);

    // Trouver le switch racine
    bool newracine = false;

    if (bpdu->root_priority < recepteur->priorité || (bpdu->root_priority == recepteur->priorité && comparer_mac(&bpdu->root_id, &recepteur->switchracine) < 0))
    {
        newracine = true;
        recepteur->switchracine = bpdu->root_id;
        recepteur->prioracine = bpdu->root_priority;
    }

    if (newracine)
    {
        TrameEthernet *newtrame = trame;
        for (size_t i = 0; i < recepteur->taille_tabdecomm; i++)
        {
            // si c'est un equipement de type SWITCH
            //  a coder
            trame_BPDU(newtrame, recepteur->switchracine, recepteur->prioracine, recepteur->portracine, recepteur->mac, recepteur->priorité);
            envoyer_trameBPDU(reso, trame, trouver_switch_par_mac(reso, &recepteur->tabdecomm[i].mac));
        }
    }
}

void trame_BPDU2(TrameEthernet *trame, MAC root_id, int couttoracine, MAC emmeteur, size_t port)
{

    memset(trame->preambule, 0xAA, 7);
    trame->sfd = 0xAB;

    uint8_t stp_mac[6] = {0x01, 0x80, 0xC2, 0x00, 0x00, 0x00};
    memcpy(trame->destination.bytes, stp_mac, 6);
    trame->source = emmeteur;
    trame->type = 0x4242;

    BPDU2 bpdu;
    bpdu.racinemac = root_id;
    bpdu.cout = couttoracine;
    bpdu.emmetteurmac = emmeteur;
    bpdu.emmetteurport = port;

    memcpy(trame->data, &bpdu, sizeof(BPDU2));
    trame->taille_data = sizeof(BPDU2);
    trame->fcs = 0;
}

void envoyer_trameBPDU2(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur)
{
    if (recepteur == NULL)
    {
        printf("\n");
        return;
    }

    int port = trouver_port_vers_mac(recepteur, &trame->source);
    if (port == -1)
    {
        printf("Port inconnu pour cette source.\n");
        return;
    }
    recevoir_trameBPDU2(reso, recepteur, trame, port);
}

void recevoir_trameBPDU2(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception)
{
    if (trame->type != 0x4242)
    {
        printf("Trame non BPDU reçue.\n");
        return;
    }

    BPDU2 *bpdu = (BPDU2 *)(trame->data);

    size_t index_eq_recepteur = trouver_equipement_par_mac(reso, &recepteur->mac);
    size_t index_eq_emetteur = trouver_equipement_par_mac(reso, &bpdu->emmetteurmac);

    size_t cable_idx = index_cable(reso, (cable){index_eq_recepteur, index_eq_emetteur, 0});
    if (cable_idx == (size_t)-1)
    {
        printf("Erreur : câble non trouvé entre l’émetteur et le récepteur\n");
        return;
    }
    int cout_cable = reso->cable[cable_idx].poids_lien;
    int nouveau_cout_total = bpdu->cout + cout_cable;

    if (comparer_mac(&bpdu->racinemac, &recepteur->switchracine) < 0 ||
        (comparer_mac(&bpdu->racinemac, &recepteur->switchracine) == 0 &&
         nouveau_cout_total < recepteur->coutracine))
    {

        // Màj
        recepteur->switchracine = bpdu->racinemac;
        recepteur->coutracine = nouveau_cout_total;
        recepteur->portracine = port_reception;

        TrameEthernet new_trame;
        trame_BPDU2(&new_trame,
                    recepteur->switchracine,
                    recepteur->coutracine,
                    recepteur->mac,
                    recepteur->portracine);

        for (size_t i = 0; i < recepteur->taille_tabdecomm; i++)
        {
            if (i == port_reception)
            { // on ne renvoie pas sur le port entrant, logiq
                continue;
            }
            envoyer_trameBPDU2(reso, &new_trame, trouver_switch_par_mac(reso, &recepteur->tabdecomm[i].mac));
        }
    }
}

void trame_BPDU3(TrameEthernet *trame, MAC envoyeur)
{

    memset(trame->preambule, 0xAA, 7);
    trame->sfd = 0xAB;

    uint8_t stp_mac[6] = {0x01, 0x80, 0xC2, 0x00, 0x00, 0x00};
    memcpy(trame->destination.bytes, stp_mac, 6);
    trame->source = envoyeur;
    trame->type = 0x4242;

    memcpy(trame->data, &envoyeur, sizeof(MAC));
    trame->taille_data = sizeof(MAC);
    trame->fcs = 0;
}

void envoyer_trameBPDU3(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur)
{
    if (recepteur == NULL)
    {
        printf("\n");
        return;
    }

    int port = trouver_port_vers_mac(recepteur, &trame->source);
    if (port == -1)
    {
        printf("Port inconnu pour cette source.\n");
        return;
    }
    recevoir_trameBPDU3(reso, recepteur, trame, port);
}

void recevoir_trameBPDU3(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception)
{
    if (trame->type != 0x4242)
    {
        printf("Trame non BPDU reçue.\n");
        return;
    }

    recepteur->tabdecomm[port_reception].statut = 'D';
}

void envoyer_trameBPDU4(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur)
{
    if (recepteur == NULL)
    {
        printf("\n");
        return;
    }

    int port = trouver_port_vers_mac(recepteur, &trame->source);
    if (port == -1)
    {
        printf("Port inconnu pour cette source.\n");
        return;
    }
    recevoir_trameBPDU4(reso, recepteur, trame, port);
}

void recevoir_trameBPDU4(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception)
{
    if (trame->type != 0x4242)
    {
        printf("Trame non BPDU reçue.\n");
        return;
    }

    const MAC *envoyeur = (const MAC *)(trame->data);
    bool adejaR = false;
    for (size_t i = 0; i < recepteur->taille_tabdecomm; i++)
    {
        if (recepteur->tabdecomm[i].statut == 'R')
        {
            adejaR = true;
            break;
        }
    }
    if (!adejaR)
    {
        recepteur->tabdecomm[recepteur->portracine].statut = 'R';
        TrameEthernet gpadid;
        trame_BPDU3(&gpadid, recepteur->mac);
        envoyer_trameBPDU3(reso, &gpadid, trouver_switch_par_mac(reso, &recepteur->tabdecomm[recepteur->portracine].mac));

        TrameEthernet trame4;
        trame_BPDU3(&trame4, recepteur->mac);
        for (size_t j = 0; j < recepteur->taille_tabdecomm; j++)
        {
            if (recepteur->tabdecomm[j].statut == 'R' || comparer_mac(&recepteur->tabdecomm[j].mac, envoyeur) == 0)
            {
                continue;
            }
            envoyer_trameBPDU4(reso, &trame4, trouver_switch_par_mac(reso, &recepteur->tabdecomm[j].mac));
        }
    }
}

void envoyer_trameBPDU5(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur)
{
    if (recepteur == NULL)
    {
        printf("\n");
        return;
    }

    int port = trouver_port_vers_mac(recepteur, &trame->source);
    if (port == -1)
    {
        printf("Port inconnu pour cette source.\n");
        return;
    }
    recevoir_trameBPDU5(reso, recepteur, trame, port);
}

void recevoir_trameBPDU5(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception)
{
    if (trame->type != 0x4242)
    {
        printf("Trame non BPDU reçue.\n");
        return;
    }
    const MAC *envoyeur = (const MAC *)(trame->data);
    for (size_t i = 0; i < recepteur->taille_tabdecomm; i++)
    {
        if (recepteur->tabdecomm[i].statut == ' ')
        {
            recepteur->tabdecomm[i].statut = 'B';
        }
    }
    TrameEthernet trame5;
    trame_BPDU3(&trame5, recepteur->mac);
    for (size_t j = 0; j < recepteur->taille_tabdecomm; j++)
    {
        if (recepteur->tabdecomm[j].statut == 'R' || comparer_mac(&recepteur->tabdecomm[j].mac, envoyeur) == 0)
        {
            continue;
        }
        envoyer_trameBPDU5(reso, &trame5, trouver_switch_par_mac(reso, &recepteur->tabdecomm[j].mac));
    }
}

//--- Trouver port selon MAC ---
int trouver_port_vers_mac(switch_ *sw, MAC *mac_voisin)
{
    for (size_t i = 0; i < sw->taille_tabdecomm; i++)
    {
        if (comparer_mac(&sw->tabdecomm[i].mac, mac_voisin) == 0)
            return i;
    }
    return -1;
}

switch_ *trouver_switch_par_mac(reseau_local *r, MAC *mac)
{
    for (size_t i = 0; i < r->ordre; i++)
    {
        if (r->equipements[i].type == SWITCH)
        {
            if (comparer_mac(&r->equipements[i].switchh.mac, mac) == 0)
            {
                return &r->equipements[i].switchh;
            }
        }
    }
    return NULL; // Pas trouvé
}

size_t trouver_equipement_par_mac(reseau_local *r, MAC *mac)
{
    for (size_t i = 0; i < r->ordre; i++)
    {
        if (comparer_mac(r->equipements[i].type == SWITCH
                             ? &r->equipements[i].switchh.mac
                             : &r->equipements[i].station.mac,
                         mac) == 0)
        {
            return i;
        }
    }
    return UNKNOWN_INDEX;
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
    return UNKNOWN_INDEX;
}