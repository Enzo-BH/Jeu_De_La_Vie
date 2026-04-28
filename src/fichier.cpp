#include "../headers/Fichier.hpp"
#include "../headers/Cellules/EtatMort.hpp"
#include "../headers/Cellules/EtatVivant.hpp"
#include <fstream>
#include <iostream>
using namespace std;

Grille* Fichier::ChargerGrille(const string& Nom) {
    //Lit un fichier txt contenant hauteur largeur et une matrice de 0 et 1
    ifstream fichier(Nom);

    //Verifie l'ouverture du fichier
    if (!fichier.is_open()) {
        cout << "\nImpossible d'ouvrir le fichier : " << Nom << endl;
        return 0;
    }
    int hauteur, largeur;
    //Verifie le format des dimension
    if (!(fichier >> hauteur >> largeur)) {
        cout << "\nformat invalide pour les dimensions (hauteur largeur)." << endl;
        return 0;
    }
    //Création de la grille avec les dimensions lues
    Grille* grille = new Grille(largeur, hauteur);
    //Lecture des cellules 
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            int val;
            //Verifie si il ne manque pas de valeur
            if (!(fichier >> val)){
                cout<< "Nombre de cellule insuffisant pour la grille à la ligne " << y+1 << "." << endl;
                delete grille;
                return 0;}
            //Verifie que la valeur est correcte 0 ou 1
            if (val != 0 && val != 1){
                cout << "Valeur impossible :" << val << ", a la ligne " << y+1 << ", colonne " << x+1 << endl;
                delete grille;
                return 0; }
            //Si tout est bon
            //Modifie l'état de la cellule selon la valeur lue
            grille->ModifCellule(x, y, val == 1);
        }
    }
    //Vérifie qu'il n'y a pas de cellules en trop que les dimensions données
    int extra;
    if (fichier >> extra) {
        cout << "\nLes dimensions sont plus petites que le nombre de cellule" << endl;
        delete grille; //Libére de la mémoire
        return 0;
    }
    fichier.close();
    return grille;
}


void Fichier::SauvegarderGrille(Grille* grille, const string& nomFichier, int iteration) {
    //Ouvre un fichier en mode écriture ou ajout selon l'itération
    ofstream sortie;

    //Pour l'iteration 0 on crée un nouveau fichier
    if (iteration == 0) sortie.open(nomFichier, ios::out);
    //Sinon on ajoute à la fin du fichier existant
    else sortie.open(nomFichier, ios::app);
    //Vérifie l'ouverture du fichier pour l'écriture
    if (!sortie.is_open()) {
        cout << "\nImpossible d'ouvrir le fichier pour ecriture : " << nomFichier << endl;
        return;
    }

    //Ecrit un titre avec le numéro d'itération puis la taille de la grille et son contenu
    sortie << "Iteration " << iteration << ":\n";
    //Écrit la hauteur puis la largeur
    sortie << grille->GetHauteur() << " " << grille->GetLargeur() << "\n";

    //Écrit la matrice de 0 et 1 représentant la grille de cellules
    for (int y = 0; y < grille->GetHauteur(); ++y) {
        for (int x = 0; x < grille->GetLargeur(); ++x) {
            //Convertit l'état de la cellule en 0 ou 1 selon son état
            sortie << grille->GetCellulePrecise(x, y)->ToChar() << " ";
        }
        sortie << "\n";
    }
    sortie << "\n"; //Saut de ligne pour séparer les itérations
    sortie.close();
}
