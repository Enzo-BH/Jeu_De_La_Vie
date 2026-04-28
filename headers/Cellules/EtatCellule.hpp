#pragma once
#include <string>

//Classe abstraite représentant l'état d'une cellule
class EtatCellule {
public:
    //DESTRUCTEUR VIRTUEL
    virtual ~EtatCellule() = default;

    virtual const EtatCellule* EtatSuivant(int voisinsVivants) const = 0;
    /*Retourne le pointeur vers l'état suivant selon le nombre de voisins vivants*/
    virtual bool EstVivante() const = 0;
    /*Retourne vrai si la cellule est vivante fausse sinon*/
    virtual std::string ToChar() const = 0;
    /*Pour l'affichage 1 ou 0*/
};
