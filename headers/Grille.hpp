#pragma once
#include "Cellules/Cellule.hpp"
#include <vector>
#include <string>

class Grille {
private:
    int largeur_;  //largeur de la grille
    int hauteur_; //hauteur de la grille
    std::vector<std::vector<Cellule*>> cellules_; // cellules_[ligne][colonne] y et x

public:
    //CONSTRUCTEUR ET DESTRUCTEUR
    Grille(int largeur, int hauteur);
    ~Grille();

    //LES ACCESSEURS
    int GetLargeur() const;
    int GetHauteur() const;

    Cellule* GetCellulePrecise(int x, int y) const;
    /*Retourne un pointeur vers la cellule aux coordonnée x et y*/

    void ModifCellule(int x, int y, bool vivant);
    /*Modifie l'etat de la cellule aux coordonnées x et y selon vivant (true = vivante, false = morte)*/

    int CompterVoisinsVivants(int x, int y) const;
    /*Compte le nombre de voisins vivants de la cellule aux coordonnées x et y*/
};
