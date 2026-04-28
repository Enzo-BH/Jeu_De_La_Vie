#include "../headers/Grille.hpp"
#include "../headers/Cellules/EtatMort.hpp"
#include "../headers/Cellules/EtatVivant.hpp"
#include "../headers/Cellules/Cellule.hpp"
#include <iostream>
using namespace std;

Grille::Grille(int largeur, int hauteur) : largeur_(largeur), hauteur_(hauteur) {
    //Initialisation d'une grille de hauteur (nb de lignes) et largeur (nb de colonnes) remplie avec des cellules mortes
    
    cellules_.resize(hauteur_);
    for (int y = 0; y < hauteur_; ++y) {
        cellules_[y].resize(largeur_);
        for (int x = 0; x < largeur_; ++x) {
            //Chaque cellule est allouée dynamiquement et initialisée "morte"
            cellules_[y][x] = new Cellule(&ETAT_MORT); 
        }
    }
}

Grille::~Grille() {
    //Libère la mémoire allouée pour chaque cellule.
    for (int y = 0; y < hauteur_; ++y) {
        for (int x = 0; x < largeur_; ++x) {
            delete cellules_[y][x]; }
    }
}
//retourne la largeur et la hauteur de la grille
int Grille::GetLargeur() const { 
    return largeur_;  }
int Grille::GetHauteur() const { 
    return hauteur_;  }

Cellule* Grille::GetCellulePrecise(int x, int y) const {
    //Retourne un pointeur vers la cellule aux coordonnées x et y en mode torique
    x = (x + largeur_) % largeur_;
    y = (y + hauteur_) % hauteur_;
    return cellules_[y][x];
}

void Grille::ModifCellule(int x, int y, bool vivant) {
    //Modifie l'état de la cellule aux coordonnées x et y selon vivant (true = vivante, false = morte)
    Cellule* cellule = GetCellulePrecise(x, y);
    if (vivant)
         { cellule->SetEtat(&ETAT_VIVANT); }
    else
        { cellule->SetEtat(&ETAT_MORT); } 
    }

int Grille::CompterVoisinsVivants(int x, int y) const {
    //Compte le nombre de voisins vivants (verifie les 8 cases autour)
    int count = 0;

    //Boucle sur les voisins
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            //Ignore la cellule elle meme
            if (dx == 0 && dy == 0) continue;
            //Coordonnées torique du voisin
            int nx = (x + dx + largeur_) % largeur_;
            int ny = (y + dy + hauteur_) % hauteur_;
            //Vérifie si le voisin est vivant
            if (cellules_[ny][nx]->EstVivante()) {
                ++count; }
        }
    }
    return count;
}