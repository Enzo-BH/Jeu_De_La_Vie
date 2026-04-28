#pragma once
#include "EtatCellule.hpp"
#include <string>

class Cellule {
private:
    const EtatCellule* etat_; //Pointeur vers l’état actuel

public:
    //CONSTRUCTEUR ET DESTRUCTEUR
    Cellule(const EtatCellule* etatInitial);
    ~Cellule() = default;

    //LES ACCESSEURS
    void SetEtat(const EtatCellule* nouvelEtat);
    /*Initialise l'état de la cellule à nouveletat*/
    bool EstVivante() const;
    /*Retourne vrai ou faux selon l'etat de la Cellule*/

    std::string ToChar() const;
    /*Retourne 1 ou 0 selon l'état de la cellule*/
    const EtatCellule* CalculerEtatFutur(int voisinsVivants) const;
    /*Retourne le pointeur vers l'état futur selon le nombre de voisins vivants*/
};
