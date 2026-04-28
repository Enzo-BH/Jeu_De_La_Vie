#include "../headers/Cellules/EtatVivant.hpp"
#include "../headers/Cellules/EtatMort.hpp"

//Définition de l'instance globale ETAT_VIVANT
EtatVivant ETAT_VIVANT;

const EtatCellule* EtatVivant::EtatSuivant(int voisinsVivants) const {
    //Si une cellule vivante a 2 ou 3 voisins vivants elle reste vivante
    if (voisinsVivants == 2 || voisinsVivants == 3) {
        return &ETAT_VIVANT;
    } //Sinon elle meurt
    else { return &ETAT_MORT; }
}

bool EtatVivant::EstVivante() const {
    //Retourne vrai pour une cellule vivante
    return true; }

std::string EtatVivant::ToChar() const {
    //Affiche 1 pour une cellule vivante
    return "1"; }
