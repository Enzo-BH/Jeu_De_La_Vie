#include "../headers/Cellules/Cellule.hpp"

//Creation d'une cellule avec un etat initial ETAT_MORT ou ETAT_VIVANT
Cellule::Cellule(const EtatCellule* etatInitial): etat_(etatInitial) {}

//Change l'etat de la cellule en remplacant simplement le pointeur
void Cellule::SetEtat(const EtatCellule* nouvelEtat) {
    etat_ = nouvelEtat;
}

//Retourne son etat actuel true ou false
bool Cellule::EstVivante() const {
    return etat_->EstVivante(); 
}

//Selon l'etat actuel retourne 1 ou 0
std::string Cellule::ToChar() const {
    return etat_->ToChar(); 
}

//Selon l'etat actuel et le nombre de voisins vivants on retourne l'état futur
const EtatCellule* Cellule::CalculerEtatFutur(int voisinsVivants) const {
    return etat_->EtatSuivant(voisinsVivants); }
