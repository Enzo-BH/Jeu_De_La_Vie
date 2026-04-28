#pragma once
#include "EtatCellule.hpp"

// Etat concret : cellule vivante
class EtatVivant : public EtatCellule {
public:

    const EtatCellule* EtatSuivant(int voisinsVivants) const override;
    /*Retourne le pointeur vers l'état suivant selon le nombre de voisins vivants*/
    bool EstVivante() const override;
    /*Retourne vrai si la cellule est vivante fausse sinon*/
    std::string ToChar() const override;
    /*Pour l'affichage 1 ou 0*/
};

extern EtatVivant ETAT_VIVANT;
/*Déclaration de l'instance globale ETAT_VIVANT (définie dans EtatVivant.cpp)*/
