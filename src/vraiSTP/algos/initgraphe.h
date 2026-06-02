#ifndef INITGRAPHE_H
#define INITGRAPHE_H

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define TAILLE_MAC 48
#define TAILLE_IPV4 4
#define NB_DE_PORTS_MAX 16
static const size_t UNKNOWN_INDEX = -1;

typedef struct
{
    uint8_t bytes[6];
} MAC;

typedef struct
{
    uint8_t bytes[4]; // 130.79.80.21 → {130, 79, 80, 21}
} IPV4;

typedef struct station_
{
    MAC mac;
    IPV4 ipv4;
} station_;

typedef struct table_de_commutation_
{
    MAC mac;
    size_t interface_port;
    char statut;
} table_de_commutation_;

typedef struct switch_
{
    MAC mac;
    size_t nombredeports;
    int priorité;
    size_t capacite_tabdecomm;
    size_t taille_tabdecomm;
    table_de_commutation_ *tabdecomm;
    MAC switchracine;
    int prioracine;
    size_t portracine;
    int coutracine;
} switch_;

typedef struct cable
{
    size_t eq1;
    size_t eq2;
    size_t poids_lien;
} cable;

typedef enum
{
    STATION,
    SWITCH
} TypeEquipement;

typedef struct
{
    TypeEquipement type;
    union
    {
        station_ station;
        switch_ switchh; // parce qu'1 h ça marche pas dcp j'en mets 2, OUI j'AI DECIDE QUE CA S'APPELERAIT UN SWITCH ET J'SUIS OBSTINEE OK ?
    };
} Equipement;

typedef struct reseau_local
{
    size_t ordre;
    size_t equipement_capacite;
    Equipement *equipements;
    size_t nb_câble;
    size_t cable_capacite;
    cable *cable;
    IPV4 ip;
    int masque;
} reseau_local;

typedef struct trame_ethernet
{
    uint8_t preambule[7];
    uint8_t sfd;
    MAC destination;
    MAC source;
    uint16_t type;      // 0x0800, 0x0806, etc.
    uint8_t data[1500]; // données utiles
    int taille_data;
    uint32_t fcs; // peut rester simulé ou à 0
} TrameEthernet;

typedef struct BPDU //Trouver le switch racine.
{
    MAC root_id;         // MAC du switch racine
    int root_priority;   // Priorité du switch racine
    MAC sender_id;       // MAC de l'émetteur
    int sender_priority; // Priorité de l'émetteur
    size_t port_id;      // Identifiant du port d'envoi (simulé ici)
} BPDU;

typedef struct BPDU2 //Trouver le root port.
{
    MAC racinemac;        // MAC du switch racine
    int cout;             // Coût cumulatif jusqu'à la racine
    MAC emmetteurmac;     // MAC de l’émetteur
    size_t emmetteurport; // Port d’émission
} BPDU2;

void charger_reseau_depuis_fichier(const char *nom_fichier, reseau_local *r);
void string_to_ipv4(const char *str, IPV4 *ip);
void string_to_mac(const char *str, MAC *mac);
void init_reseau(reseau_local *r);
void deinit_reseau(reseau_local *r);
size_t ordre(reseau_local const *r);
void ajouter_equipement(reseau_local *r, Equipement e);
bool existe_cable(reseau_local const *r, cable c);
bool add_cable(reseau_local *r, cable c);
void mac_to_string(MAC *mac, char *buffer);
void ipv4_to_string(IPV4 *ip, char *buffer);

#endif
