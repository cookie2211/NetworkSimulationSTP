#ifndef ALGOS_H
#define ALGOS_H

#include <stdbool.h>
#include <stdint.h>


void lancer_STP(reseau_local *r);

void trame_BPDU(TrameEthernet *trame, MAC macracine, int prioracine, size_t portracine, MAC sender, int sender_priority);

void recevoir_trameBPDU_findSwtichRoot(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception);
void envoyer_trameBPDU_findSwtichRoot(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur);

void trame_BPDU2(TrameEthernet *trame, MAC root_id, int cost_to_root, MAC emmeteur, size_t port);

void envoyer_trameBPDU_BestWayToRoot(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur);
void recevoir_trameBPDU_BestWayToRoot(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception);

void trame_BPDU3(TrameEthernet *trame, MAC envoyeur);

void envoyer_trameBPDU_findRootPort(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur);
void recevoir_trameBPDU_findRootPort(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception);

void envoyer_trameBPDU_DesignatedPortByRoot(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur);
void recevoir_trameBPDU_DesignatedPortByRoot(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception);

void envoyer_trameBPDU_BlockPorts(reseau_local *reso, TrameEthernet *trame, switch_ *recepteur, bool visited[]);
void recevoir_trameBPDU_BlockPorts(reseau_local *reso, switch_ *recepteur, TrameEthernet *trame, size_t port_reception, bool visited[]);

int comparer_mac(const MAC *a, const MAC *b);
int trouver_port_vers_mac(switch_ *sw, MAC *mac_voisin);
switch_ *trouver_switch_par_mac(reseau_local *r, MAC *mac);
size_t trouver_equipement_par_mac(reseau_local *r, MAC *mac);
size_t index_cable(reseau_local const *reso, cable c);

#endif