# Racleur-mobile
Utiliser son smartphone pour contrôler 2 racleurs avec un ESP8266 et 6 relais

## Description
Petite création pour gagner en efficacité au travail : Contrôler 2 racleurs à corde avec mon téléphone

## La petite histoire
A la ferme, nous avons 2 racleurs qui nous permettent de garder le bâtiment des vaches propre. Pratique, mais pas tant que ça : ils sont lancés manuellement pour éviter que les animaux qui ne sont pas habitués se fassent renverser par le racleur. En plus, on ne peut les lançer que depuis un boitier situé dans la laiterie à l'autre bout du batiment.

Le système fonctionnait bien, mais dernièrement l'usure se fait sentir : les racleurs ont tenddance a coincer au bout du batiment à cause d'un défaut dans le béton qui les fait forcer et donc, croyant qu'il est arrivé au bout de sa course, le racleur repart en arrière, laissant le lisier en tas à l'endroit où les vaches sortent pâturer. 

Provisoirement, la solution est d'ecarter légèrement le volet qui coince, mais comme le cycle prend bien 15 à 20 minutes, il arrive que je parte faire autre chose en attendant, et donc le racleur repart avant que je revienne l'aider. Comme c'est pas très pratique de repartir à la laiterie pour le remettre à avancer et de revenir à l'autre bout du batiment, j'ai créé ce système qui me permet de prendre le contrôle du racleur directement avec mon portable via une interface web. 

## Les composants
L'installation est abordable : 
- 1 carte ESP 8266 ~12€ (https://amzn.eu/d/7eKbfdN)
- Quelques cables dupont ~10€ (lot de 120 qui pourra servir à de futurs projets : https://amzn.eu/d/2k6qwgw)
- 6 relais commandables en 5VDC ~13€ (Lot de 10 https://amzn.eu/d/a3vkkF7)

Coût total du projet : environ 35€


## Fonctionnement
Avant de commencer le projet, il faut comprendre le fonctionnement du système du racleur. 
Il suffit d'ouvrir le boitier de commande et, avec quelques connaissances en electricité, on comprend asses vite le système. 

Pour ma part, le fonctionnement est assez simple : Pour un racleur, 1 bouton à 2 voies (une voie pour la marche avant, une voie pour la marche arrière), et 1 bouton STOP.
Le plus simple dans une telle installation est d'installer des relais qui vont simuler un appui sur le bouton voulu en shuntant l'entrée et la sortie du bouton.

A noter : 
Dans mon cas, le bouton avant/arrière est NO (Normally Open), ce qui signifie qu'en position de repos, le circuit est ouvert et donc le courant ne circule pas.
Mais le bouton STOP lui est NC (Normally Closed) et donc il agit à l'inverse de l'autre bouton : En position de repos, le circuit est fermé, donc le courant circule et donc c'est l'ouverture du circuit, déclenchée par l'appui sur le bouton, qui va donner l'ordre au système d'arrêter le racleur. C'est le même principe qu'un arrêt d'urgence. Cela aura son importance au moment de brancher les relais.

## Montage sur plaquette d'essais
Bon, une fois qu'on à compris comment tout fonctionne, on passe au montage de notre système : 

<img width="1009" height="886" alt="Scheme-it-export-racleur-2025-09-06-02-45" src="https://github.com/user-attachments/assets/48e6fe29-5b77-4c18-b18d-f55343df79c0" />

Avec les connecteurs dupont on relie les relais à l'ESP de la manière suivante : Masse commune entre tous les relais relié à une broche G ou GND selon la marque de la carte, puis le côté NC du relais sur les connecteurs Dx de l'ESP (D1 pour le relais 1, D2 pour le relais 2, etc..., ce sera plus facile au moment de la programmation).

## Codage
A suivre très bientôt ...
