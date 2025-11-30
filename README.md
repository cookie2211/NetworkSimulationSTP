## Simulation du protocole STP (Spanning Tree Protocol)

Ce projet est une simulation du protocole STP (802.1D) codée en C, permettant de déterminer dynamiquement l’arbre couvrant d’un réseau de switches Ethernet.
Deux modes de fonctionnement sont proposés :

GodMode : une version simplifiée où toutes les informations sont connues (racine, coûts, ports…).

VraiSTP : une simulation réaliste utilisant un pseudo-envoi de trames BPDU, reproduisant étape par étape le comportement du vrai protocole STP.

## Fonctionnalités principales
### Gestion complète des trames BPDU

Le projet implémente plusieurs types de trames (BPDU, BPDU2, BPDU3, BPDU4, BPDU5), permettant de simuler :
  - l’élection du switch racine
  - la sélection des ports root / désignés
  - la propagation des coûts
  - l’état final des ports (Root, Designated, Blocked)

### Détection automatique des relations entre équipements

Les switches se connectent en fonction d’un fichier de description contenant :
  - des stations (PC)
  - des switches
  - des liens avec poids (coût STP)

### Simulation fidèle du protocole STP

Le système :
  - Envoie des BPDUs initiaux
  - Calcule la racine
  - Met à jour les coûts selon les câbles
  - Diffuse les nouvelles informations
  - Bloque les ports pour éviter les boucles

## Comment cela fonctionne ?
### 1. Créer le fichier de configuration du réseau

cela fonctionne avec un fichier.txt qui contiendra les informations sur le réseau. 
Exemple :
```
5 5
2;01:01:01:01:01:01;8;1024
2;02:02:02:02:02:02;8;512
2;03:03:03:03:03:03;8;256
1;AA:AA:AA:AA:AA:AA;10.0.0.1
1;BB:BB:BB:BB:BB:BB;10.0.0.2
0;1;4
0;2;19
1;2;4
0;3;0
2;4;0
```
1ere ligne : nombre_de_machines nombre_de_cables

lignes 2 a 6 : Switch / Station ; adresse MAC ; priorité ou IP

lignes 7 a 11: Câbles sous la forme machine1 ; machine2 ; poids_de_la_liaison

### 2. Compiler
pour compiler il faut aller a l'endroit ou il y a un Makefile et taper la commande 'make'
```
make
```

### 3. Executer

il suffit ensuite d'inclure ce fichier dans la commande pour lancer le programme:
```
./bin/STP ./fichiers_reseau/minitest.txt
```


## Licence

Projet distribué sous licence **MIT**. Voir le fichier `LICENSE` pour plus d’informations.
