#pragma once
#include "Grille.hpp"
#include <string>

class Fichier {
public:

    static Grille* ChargerGrille(const std::string& Nom);
    /*Charge une grille depuis un fichier et retourne un pointeur vers la grille créée. Retourne 0 en cas d'erreur*/
    static void SauvegarderGrille(Grille* grille, const std::string& nomFichier, int iteration);
    /*Sauvegarde l'état de la grille dans le fichier spécifié avec le numéro d'itération*/
};
