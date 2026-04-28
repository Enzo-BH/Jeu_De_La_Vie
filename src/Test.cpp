#include "../headers/Jeu.hpp"
#include "../headers/Grille.hpp"
#include <cassert>
#include <vector>
#include <iostream>

// Fonction simple pour tester le Jeu de la Vie
void TestJeuDeLaVie(const std::vector<std::vector<int>>& grilleInitiale, const std::vector<std::vector<int>>& grilleAttendue, int iterations) {

    int hauteur = grilleInitiale.size();
    int largeur = grilleInitiale[0].size();
    Grille* grille = new Grille(largeur, hauteur);

    // Initialisation de la grille
    for (int y = 0; y < hauteur; ++y)
        for (int x = 0; x < largeur; ++x)
            grille->ModifCellule(x, y, grilleInitiale[y][x] == 1);

    // Création du jeu
    Jeu jeu(grille);

    // Effectuer les itérations
    for (int i = 0; i < iterations; ++i)
        jeu.NouvelleGeneration();

    // Vérification avec assert
    for (int y = 0; y < hauteur; ++y)
        for (int x = 0; x < largeur; ++x)
            assert(grille->GetCellulePrecise(x, y)->EstVivante() == (grilleAttendue[y][x] == 1));

    delete grille;

    std::cout << "Test passé après " << iterations << " itérations !" << std::endl;
}

int main() {
    // ===== Test 1 : Blinker (oscillateur 3 cellules) =====
    std::vector<std::vector<int>> blinkerInitial = {
        {0, 1, 0},
        {0, 1, 0},
        {0, 1, 0}
    };

    std::vector<std::vector<int>> blinkerAttendu = {
        {0, 0, 0},
        {1, 1, 1},
        {0, 0, 0}
    };

    TestJeuDeLaVie(blinkerInitial, blinkerAttendu, 1);

    // ===== Test 2 : Block (stable) =====
    std::vector<std::vector<int>> blockInitial = {
        {1, 1},
        {1, 1}
    };

    std::vector<std::vector<int>> blockAttendu = blockInitial; // Stable, reste identique
    TestJeuDeLaVie(blockInitial, blockAttendu, 1);

    std::cout << "\nTous les tests unitaires simples sont passés !" << std::endl;

    return 0;
}
