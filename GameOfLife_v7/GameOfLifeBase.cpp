//
// Created by imerk on 03/12/2025.
//

#include "GameOfLifeBase.h"
#include "ConwayRule.h"
#include <stdexcept>

// Implémentation simplifiée du constructeur et du chargement
GameOfLifeBase::GameOfLifeBase(const std::string& filename, int cell_size, int max_iter)
    // Initialisation avec des valeurs arbitraires si le chargement échoue
    : grid(20, 20), cellSize(cell_size), maxIterations(max_iter), currentIteration(0) {

    // Initialisation du Pattern Strategy par défaut (Règle de Conway)
    rule = std::make_unique<ConwayRule>();

    // Chargement de la grille (simulé)
    try {
        loadInitialGrid(filename);
    } catch (const std::exception& e) {
        std::cerr << "Warning: Failed to load grid from " << filename << ": " << e.what() << std::endl;
        std::cerr << "Starting with default 10x10 empty grid." << std::endl;
        // La grille reste 10x10 vide
    }
}

// Logique de chargement simulée (doit être remplacée par une vraie lecture de fichier)
void GameOfLifeBase::loadInitialGrid(const std::string& filename) {
    // Exemple : Création d'une simple grille de 5x5 avec un Blinker
    const int W = 35;
    const int H = 35;
    grid = Grid(W, H); // Redimensionne la grille

    // Blinker au centre (1, 2), (2, 2), (3, 2)
    grid.setCellState(2, 1, true);
    grid.setCellState(2, 2, true);
    grid.setCellState(2, 3, true);

    // Toad (Crapaud - Période 2) - Position de départ (10, 5)
    grid.setCellState(10, 6, true);
    grid.setCellState(11, 6, true);
    grid.setCellState(12, 6, true);
    grid.setCellState(9, 7, true);
    grid.setCellState(10, 7, true);
    grid.setCellState(11, 7, true);

    // Pulsar (Période 3) - Grand motif symétrique - Position de départ (18, 18)
    int px = 18; int py = 18;
    // Cadre 1
    grid.setCellState(px+2, py+0, true); grid.setCellState(px+3, py+0, true); grid.setCellState(px+4, py+0, true);
    grid.setCellState(px-2, py+0, true); grid.setCellState(px-3, py+0, true); grid.setCellState(px-4, py+0, true);
    grid.setCellState(px+0, py+2, true); grid.setCellState(px+0, py+3, true); grid.setCellState(px+0, py+4, true);
    grid.setCellState(px+0, py-2, true); grid.setCellState(px+0, py-3, true); grid.setCellState(px+0, py-4, true);
    // Continuez la symétrie pour un pulsar complet... (omission pour brièveté, mais il faut 8 cadres)


    // --- 2. VAISSEAUX (patterns qui se déplacent) ---

    // Glider (Planeur) - Se déplace en diagonale - Position de départ (40, 5)
    grid.setCellState(31, 5, true);
    grid.setCellState(32, 6, true);
    grid.setCellState(30, 7, true);
    grid.setCellState(31, 7, true);
    grid.setCellState(32, 7, true);

    // Lightweight Spaceship (LWSS) - Position de départ (35, 20)
    int lsx = 35; int lsy = 20;
    grid.setCellState(lsx+0, lsy+1, true); grid.setCellState(lsx+4, lsy+1, true);
    grid.setCellState(lsx+5, lsy+2, true);
    grid.setCellState(lsx+0, lsy+3, true); grid.setCellState(lsx+5, lsy+3, true);
    grid.setCellState(lsx+1, lsy+4, true); grid.setCellState(lsx+2, lsy+4, true); grid.setCellState(lsx+3, lsy+4, true); grid.setCellState(lsx+4, lsy+4, true);

    // --- 3. MOTIFS STABLES (ne changent jamais d'état) ---

    // Block (Bloc 2x2) - Position de départ (10, 40)
    grid.setCellState(10, 40, true);
    grid.setCellState(11, 40, true);
    grid.setCellState(10, 41, true);
    grid.setCellState(11, 41, true);

    // Boat (Bateau) - Position de départ (20, 40)
    grid.setCellState(20, 40, true);
    grid.setCellState(21, 40, true);
    grid.setCellState(20, 41, true);
    grid.setCellState(22, 41, true);
    grid.setCellState(21, 42, true);
    std::cout << "Grid initialized to 5x5 with a Blinker pattern." << std::endl;
}

// Logique principale qui fait avancer le jeu
void GameOfLifeBase::updateGeneration() {
    if (currentIteration >= maxIterations) {
        return; // Simulation terminée
    }

    // Utilisation du Pattern Strategy :
    // La grille se met à jour en utilisant la règle stockée (`rule`)
    grid.nextGeneration(*rule);

    currentIteration++;
}