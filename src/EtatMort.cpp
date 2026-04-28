#include "../headers/Cellules/EtatMort.hpp"
#include "../headers/Cellules/EtatVivant.hpp"

//Définition de l'instance globale ETAT_MORT
EtatMort ETAT_MORT;

const EtatCellule* EtatMort::EtatSuivant(int voisinsVivants) const {
    //Si une cellule morte a exactement 3 voisins vivants elle devient vivante
    if (voisinsVivants == 3) {
        return &ETAT_VIVANT; }
    //Sinon reste morte
    return &ETAT_MORT;
}

bool EtatMort::EstVivante() const {
    //Retourne faux pour une cellule morte
    return false;
}

std::string EtatMort::ToChar() const {
    //Affiche 0 pour une cellule morte
    return "0"; 
}
