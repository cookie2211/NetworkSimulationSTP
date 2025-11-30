#include "affichage.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

void afficher(reseau_local const *r)
{
    printf("# stations et switchs = %zu\n", ordre(r));
    printf("# câbles = %zu\n", r->nb_câble);
    printf("--stations--\n");
    for (size_t i = 0; i < ordre(r); i++)
    {
        if (r->equipements[i].type == STATION)
        {
            printf("station %ld\t Adresse Mac : ", i);
            afficher_mac(&r->equipements[i].station.mac);
            printf("\t Adresse IPv4 : ");
            afficher_ipv4(&r->equipements[i].station.ipv4);
        }
        else if (r->equipements[i].type == SWITCH)
        {
            printf("switch %ld\t Adresse Mac : ", i);
            afficher_mac(&r->equipements[i].switchh.mac);
            printf("\t priorité %d\n", r->equipements[i].switchh.priorité);
            afficher_tablecommutation(&r->equipements[i].switchh);
        }
        printf("\n");
    }

    printf("\n");
    printf("--cables--\n");
    for (size_t i = 0; i < r->nb_câble; i++)
    {
        printf("%ld - %ld\n", r->cable[i].eq1, r->cable[i].eq2);
    }
}

void afficher_mac(MAC *mac)
{
    char mac_str[18]; // 17 caractères + '\0'
    mac_to_string(mac, mac_str);
    printf("%s", mac_str);
}

void afficher_ipv4(IPV4 *ip)
{
    char ip_str[18]; // 17 caractères + '\0'
    ipv4_to_string(ip, ip_str);
    printf("%s\n", ip_str);
}

void afficher_tablecommutation(switch_ *s)
{
    printf("┌─────────────────────────────┬────────┬──────────┐\n");
    printf("│        Adresse MAC          │  Port  │  Statut  │\n");
    printf("├─────────────────────────────┼────────┼──────────┤\n");

    if (s->taille_tabdecomm != 0)
    {
        for (size_t i = 0; i < (s->taille_tabdecomm); i++)
        {
            printf("│      ");
            afficher_mac(&(s->tabdecomm[i].mac));
            printf("      │   %zu    │    %c     │ \n", s->tabdecomm[i].interface_port, s->tabdecomm[i].statut);
        }
    }
    printf("└─────────────────────────────┴────────┴──────────┘\n");
}

//& afficher correctement les trames

//& méthode pr afficher le type de trame (IPv4, IPv6, ARP)
char *get_type_trame(const TrameEthernet *trame)
{
    switch (trame->type)
    {
    case 0x0800:
        return "IPv4";
    case 0x0806:
        return "IPv6";
    case 0x86DD:
        return "ARP";
    case 0x4242:
        return "BPDU";
    default:
        return "Trame inconnue";
    }
}

//& afficher bieng pr utilisateur
//: %02x pr les print : permet de print un int ss forme d'un 2-digits en hexadecimal (2 chiffres quoi (aled (jss fatiguee jpp)))
void afficher_trame_pr_user(const TrameEthernet *trame)
{
    printf("========== TRAME ETHERNET ==========\n");
    printf("Adresse MAC destination : %02X:%02X:%02X:%02X:%02X:%02X\n", trame->destination.bytes[0], trame->destination.bytes[1], trame->destination.bytes[2], trame->destination.bytes[3], trame->destination.bytes[4], trame->destination.bytes[5]); //$ whaaa la ligne + longue que mon avenir
    printf("Adresse MAC source      : %02X:%02X:%02X:%02X:%02X:%02X\n", trame->source.bytes[0], trame->source.bytes[1], trame->source.bytes[2], trame->source.bytes[3], trame->source.bytes[4], trame->source.bytes[5]);
    printf("Type de trame           : 0x%04x (%s)\n", trame->type, get_type_trame(trame));
    printf("Données de la trame     : %s (%d octets) \n", trame_en_string(trame), trame->taille_data);
    printf("\n\n");
}

//& afficher la trame en string
char *trame_en_string(const TrameEthernet *t)
{
    int taille = t->taille_data;
    char *str = NULL;
    str = malloc((taille + 1) * sizeof(char));
    if (str == NULL)
    {
        printf("Erreur d'allocation dans le tas.\n");
        exit(1);
    }
    for (int i = 0; i < taille; i++)
    {
        uint8_t c = t->data[i];
        if (c >= 32 && c <= 126)
            str[i] = (char)c;
        else
            str[i] = '.';
        //~ ça là au dessus c pr éviter d'imprimer du kk genre des tab ou quoi qui vont juste clc, ça les remplace apr des pts
    }
    str[taille] = '\0'; //~ le dernier caractere c \0, caractere de fin de chaine
    return str;
}

//& mtn afficher la trame juste en moche pr ns paske ns osef si c beau (c faux je men fous pas jveux aussi des belles trames donnez moi mes belles trames jveux aps des trucs moches ca fait souffrir jveux pu réflexhir aled aaaa)
//& aled? :')
void afficher_trame_hexa(TrameEthernet *trame)
{
    printf("========== TRAME ETHERNET - HEXADECIMAL ==========\n");
    //& préambule (7o)
    for (int i = 0; i < 7; i++)
    { //~ 7 taille de preambule
        printf("%02x ", trame->preambule[i]);
    }
    //& sfd (1o)
    printf("%02x ", trame->sfd); //~ 1 octet (1 uint_8 = 1 char = 1 octet)
    //& MAC destination (6o)
    for (int i = 0; i < 6; i++)
    { //~ 6 taille MAC
        printf("%02x ", trame->destination.bytes[i]);
    }
    //& MAC source (6o)
    for (int i = 0; i < 6; i++)
    { //~ 6 taille MAC
        printf("%02x ", trame->source.bytes[i]);
    }
    //& type (2o)
    printf("%02x %02x ", (trame->type >> 8) & 0xFF, trame->type & 0xFF);
    //& données (trop d'octets)
    for (int i = 0; i < trame->taille_data; i++)
    {
        printf("%02x ", trame->data[i]);
    }
    //& fcs (4o)
    printf("%02x %02x %02x %02x\n", (trame->fcs >> 24) & 0xFF, (trame->fcs >> 16) & 0xFF, (trame->fcs >> 8) & 0xFF, trame->fcs & 0xFF);
}
