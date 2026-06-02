#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "initgraphe.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

void afficher(reseau_local const *r);
void afficher_mac(MAC *mac);
void afficher_ipv4(IPV4 *ip);
void afficher_tablecommutation(switch_ *s);
void afficher_trame_hexa(TrameEthernet *trame);
void afficher_data_trame(const TrameEthernet *t);
void afficher_trame_pr_user(const TrameEthernet *trame, char* txt);
char *get_type_trame(const TrameEthernet *trame);

#endif