#include "../headers/Jeu.hpp"
#include "../headers/Fichier.hpp"
#include <iostream>
using namespace std;

void ModeConsole() {
    string NomFichierDentree;
    int nbIterations = 50;

    cout << "\n__________MODE CONSOLE__________\nNom du fichier d'entree :" << endl;
    cin >> NomFichierDentree;

    //Charger la grille depuis le fichier
    Grille* grille = Fichier::ChargerGrille(NomFichierDentree);
    if (!grille) {
        cout << "La grille n'a pas pu charge, corriger le fichier d'entree\n" << endl;
        return; }
        
    //Créer le jeu avec la grille chargée
    Jeu jeu(grille);

    //Sauvegarder l'état initial
    Fichier::SauvegarderGrille(grille, NomFichierDentree + "_out.txt", 0);

    //Génerer les itérations et sauvegarder chaque état
    for (int i = 1; i <= nbIterations; i++) {
        jeu.NouvelleGeneration();
        Fichier::SauvegarderGrille(grille, NomFichierDentree + "_out.txt", i);
    }
    //Message de fin
    cout << "\nToutes les iterations sont dans : " << NomFichierDentree + "_out.txt" << endl;
    //Libération de la mémoire
    delete grille;
}

void ModeGraphique() {
    cout << "\n__________MODE GRAPHIQUE__________\nEn cours d'implementation..." << endl;
}

int main() {
    int choix;
    cout << "\n###############################" << endl;
    cout << "          JEU DE LA VIE        " << endl;
    cout << "###############################" << endl;
    cout << "2) Mode Console\n1) Mode Graphique\n0) Quitter\nVotre choix :  "<< endl;
    cin >> choix;

    switch (choix) {
        case 2:
            ModeConsole();
            break;
        case 1:
            ModeGraphique();
            break;
        case 0:
            cout << "Fin du programme.\n" << endl;
            return 0;
        default:
            cout << "Choix invalide.\n" << endl;
            //Reset le cin
            cin.clear(); cin.ignore(10000, '\n');
            break;
        }
}
