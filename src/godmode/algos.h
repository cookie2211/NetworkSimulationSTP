#ifndef ALGOS_H
#define ALGOS_H

#include <stdbool.h>
#include <stdint.h>

int comparer_mac(const MAC *a, const MAC *b);
void lancer_STP(reseau_local *r);
reseau_local *prim_pour_STP(reseau_local *reso, size_t racine);
size_t sommets_adjacents(reseau_local const *reso, size_t s, size_t sa[]);
size_t index_cable(reseau_local const *reso, cable c);
cable swap_sens_cable(cable c);
void trame_BPDU(TrameEthernet *trame, switch_ *sw_racine, switch_ *source);
int trouver_port_vers_mac(switch_ *sw, MAC *mac_voisin);
reseau_local *dijkstra_pour_STP(reseau_local *reso, size_t machine, double const *cout_du_chemin, double *distance_autre_switch);

#endif