#include "../headers/Jeu.hpp"
#include "../headers/Fichier.hpp"
#include <vector>
#include <iostream>
#include <omp.h> // Ajout pour OpenMP
using namespace std;

Jeu::Jeu(Grille* grille) {
    //Initialise le jeu avec une grille donnée et l'itération à 0
    grille_ = grille;
    iteration_ = 0;
}

//ACCESSEURS
Grille* Jeu::GetGrille() const {
    //Retourne un pointeur vers la grille du jeu
    return grille_; 
}
int Jeu::GetIteration() const {
    //Retourne le nombre d'itération actuel
    return iteration_; 
}

void Jeu::NouvelleGeneration() {
    //Calcul une nouvelle itération : compte les voisins vivants, calcul l'etat futur, stock temporairement dans un tableau (futursEtats) et met a jour les cellules
    int h = grille_->GetHauteur();
    int l = grille_->GetLargeur();
    // Tableau temporaire pour stocker l'état futur des cellules
    vector<vector<const EtatCellule*>> futursEtats(h, vector<const EtatCellule*>(l));

    //Calcul des futurs états en parallele
    #pragma omp parallel for collapse (2)
    for (int y = 0; y < h; ++y){
        for (int x = 0; x < l; ++x) {
            Cellule* c = grille_->GetCellulePrecise(x, y);
            //Compte le nombre de voisins vivants
            int voisins = grille_->CompterVoisinsVivants(x, y);
            //Calcule l'état futur de la cellule selon le nombre de voisins vivants
            futursEtats[y][x] = c->CalculerEtatFutur(voisins);
        }
    }
    //Mise à jour des cellules avec leurs futurs états
    for (int y = 0; y < h; ++y){
        for (int x = 0; x < l; ++x){
            grille_->GetCellulePrecise(x, y)->SetEtat(futursEtats[y][x]);
        }
    }
    iteration_++; //Ajoute une itération
}
