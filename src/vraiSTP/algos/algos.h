#ifndef ALGOS_H
#define ALGOS_H

#include <stdbool.h>
#include <stdint.h>
#include "initgraphe.h"
#include "affichage.h"

int comparer_mac(const MAC *a, const MAC *b);
void lancer_STP(reseau_local *r);

void trame_BPDU(TrameEthernet *trame, MAC macracine, int prioracine, size_t portracine, MAC sender, int sender_priority);
int trouver_port_vers_mac(switch_ *sw, MAC *mac_voisin);
void recevoir_trameBPDU(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception);
void envoyer_trameBPDU(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur);

switch_ *trouver_switch_par_mac(reseau_local *r, MAC *mac);
void trame_BPDU2(TrameEthernet *trame, MAC root_id, int cost_to_root, MAC emmeteur, size_t port);
void envoyer_trameBPDU2(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur);
void recevoir_trameBPDU2(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception);
size_t trouver_equipement_par_mac(reseau_local *r, MAC *mac);
size_t index_cable(reseau_local const *reso, cable c);
void trame_BPDU3(TrameEthernet *trame, MAC envoyeur);
void envoyer_trameBPDU3(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur);
void recevoir_trameBPDU3(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception);
void envoyer_trameBPDU4(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur);
void recevoir_trameBPDU4(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception);
void envoyer_trameBPDU5(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur);
void recevoir_trameBPDU5(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception);

#endif