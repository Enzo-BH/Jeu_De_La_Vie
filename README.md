# Jeu de la Vie - C++ (Orienté Objet)

Ce projet est une implémentation en C++ du **Jeu de la Vie** de Conway, avec une architecture orientée objet, extensible et modulable. Il propose deux modes : console et graphique (SFML, en cours d’implémentation), et supporte des fonctionnalités avancées comme la grille torique et la parallélisation.

---

## Sommaire
- [Description](#description)
- [Architecture](#architecture)
- [Classes principales](#classes-principales)
- [Fonctionnalités](#fonctionnalités)
- [Compilation et exécution](#compilation-et-exécution)
- [Format des fichiers](#format-des-fichiers)
- [Bonus](#bonus)
- [Auteurs](#auteurs)

---

## Description

Le **Jeu de la Vie** est un automate cellulaire où chaque cellule peut être vivante ou morte. L'évolution se fait par générations selon les règles suivantes :

1. Une cellule vivante avec 2 ou 3 voisins vivants reste vivante.
2. Une cellule vivante avec moins de 2 ou plus de 3 voisins vivants meurt.
3. Une cellule morte avec exactement 3 voisins vivants devient vivante.

Ce projet utilise le **polymorphisme** pour gérer les états des cellules (`EtatVivant` et `EtatMort`), une **grille torique** et un système de **lecture/écriture de fichiers** pour sauvegarder les itérations.

---

## Architecture

/headers
/Cellules
Cellule.hpp
EtatCellule.hpp
EtatMort.hpp
EtatVivant.hpp
Grille.hpp
Jeu.hpp
Fichier.hpp
/src
Cellule.cpp
EtatMort.cpp
EtatVivant.cpp
Grille.cpp
Jeu.cpp
Fichier.cpp
Main.cpp


---

## Classes principales

### `Cellule`
Représente une cellule unique.  
**Fonctions importantes :**
- `EstVivante()`
- `ToChar()`
- `CalculerEtatFutur(int voisinsVivants)`
- `SetEtat(const EtatCellule* nouvelEtat)`

---

### `EtatCellule` (abstraite)
Classe de base pour représenter l'état d'une cellule (vivante ou morte).  
**Méthodes virtuelles :**
- `EtatSuivant(int voisinsVivants)`
- `EstVivante()`
- `ToChar()`

### `EtatMort` et `EtatVivant`
Classes concrètes représentant les états possibles des cellules.  
Elles implémentent la logique de transition selon les règles du Jeu de la Vie.

---

### `Grille`
Gère la grille de cellules.  
**Fonctions importantes :**
- `GetCellulePrecise(x, y)` : récupère une cellule (coordonnées torique)
- `ModifCellule(x, y, vivant)` : modifie l’état d’une cellule
- `CompterVoisinsVivants(x, y)` : compte les voisins vivants autour d’une cellule
- Accesseurs : `GetLargeur()`, `GetHauteur()`

---

### `Fichier`
Permet la lecture et l’écriture des grilles dans des fichiers texte.  
- `ChargerGrille(nomFichier)` : charge une grille depuis un fichier  
- `SauvegarderGrille(grille, nomFichier, iteration)` : sauvegarde une grille dans un fichier

---

### `Jeu`
Gère l'évolution des générations.  
**Fonctions importantes :**
- `NouvelleGeneration()` : calcule la prochaine génération en utilisant OpenMP pour paralléliser le calcul des états futurs
- Accesseurs : `GetGrille()`, `GetIteration()`

---

## Fonctionnalités

- Mode console : lire une grille depuis un fichier, calculer un nombre d’itérations et sauvegarder chaque génération.
- Mode graphique (SFML) : en cours d’implémentation.
- Grille torique : les bords de la grille sont connectés pour simuler un plan infini.
- Gestion dynamique de la mémoire pour chaque cellule.
- Sauvegarde des itérations dans des fichiers texte distincts.
- Parallélisation des calculs avec OpenMP pour améliorer les performances sur les grandes grilles.

---

## Compilation et exécution

### Prérequis
- C++17 ou supérieur
- OpenMP (pour la parallélisation)
- SFML (si mode graphique activé)

### Compilation (Linux / Windows)
```bash
g++ -std=c++17 -fopenmp src/*.cpp -o JeuDeLaVie

./JeuDeLaVie
```

Choix 2 : Mode console

Choix 1 : Mode graphique (en cours)

Choix 0 : Quitter

Le fichier d’entrée doit contenir :

hauteur largeur
0 1 0 0 ...
1 0 1 1 ...
...


0 : cellule morte

1 : cellule vivante

Les dimensions doivent correspondre exactement au nombre de lignes et colonnes

Le fichier de sortie conserve le même format avec des sections par itération :

Iteration 0:
hauteur largeur
0 0 1 0 ...
1 0 0 1 ...
...

Iteration 1:
...