# Avion app Conception
## GOAL: Deplacer un avion interativement

## Description:
Simple 2D Game where we can manipualate a plane.

## Fonctionalite:
- Insertion de donnees de vol:
    - vitesse initial x
    - vitesse initial y
    - altitude initial
    - distance initial par rapport a la piste
    - vitesse de decrochage en x
    - acceleration en x (gamma x)
    - acceleration en y (gamma y)
    - acceleration en x minimum (gamma x min)
    - acceleration en y minimum (gamma y min)

- Affichage en temps reel de:
    - vitesse x
    - vitesse y
    - altitude 
    - distance restante
    - gamma x
    - gamma y

- Interaction Mouvement:
    - vitesse x:
        - keyboard bouton +\- : diminue vitesse x selon gamma x
        - si gamma x <  gamma x min => on ne peut plus manipuler gamma x
    - vitesse y:
        - keyboard bouton +\- : diminue vitesse y selon gamma y
        - si gamma y <  gamma y min => on ne peut plus manipuler gamma y

- Decrochage:
    - si vitesse x < vitesse de decrochage && avion n'est pas sur la piste: 
        - avion milatsaka + mipoka
        - Timer s'arrete
    - Regle:
        - vitesse y ne change pas. L'avion tombe juste => animation de decrochage + buttons disabled


- Lecture et sauvegarde des infos avion dans fichier: nom;vx;vy;altitude;distance;decrochage;gx;gy;gxmin;gymin

- Timer et Pause:
    - Affichage du temps passe
    - Quand on pause tout l'ecran se fige.

- Insertion de plusieurs avions et choix

### Bonus Fonctionlalite
- Sauvegarder dans un fichier les arrivees en piste
- Nitro
- MultiButton Keyboard

## Plan:
### Step 1: Load Fichier et Basics interaction (acceleration)
### Step 2: Implementation de gamma x min et gamma y min
### Step 3: Insertion de donnees et override fichier
### Step 4: Fonctionalite de decrochage
### Step 5: Timer et Pause
### Step 6: Insertion de plusieur avions et choix 

### Side Quest 2: MultiButton Keyboard 
### Side Quest 3: Sauvegarder dans un fichier les arrivees en piste
### Side Quest 4: Nitro
### Side Quest 5: Carburant

## Technologie:
- C++ SFML 3.1.0
- fichier .txt
