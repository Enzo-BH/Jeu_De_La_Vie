#pragma once
#include "Grille.hpp"
#include <string>

class Jeu {
private:
    Grille* grille_; //Pointeur vers la grille du jeu
    int iteration_; //Sert a compter le nombre d'iterations effectuées

public:
    //CONSTRUCTEUR ET DESTRUCTEUR
    Jeu(Grille* grille);
    ~Jeu() = default;

    //ACCESSEURS
    Grille* GetGrille() const;
    int GetIteration() const;

    void NouvelleGeneration();
    /*Calcul une nouvelle itération*/
};
