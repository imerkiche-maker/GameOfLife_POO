#include "GameOfLifeBase.h"
#include "ConwayRule.h"
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

// --- CONSTRUCTEUR ---

GameOfLifeBase::GameOfLifeBase(const std::string& filename, int cell_size, int max_iter)
    // Initialisation par défaut de la grille, à titre de sécurité (sera redimensionnée lors du chargement)
    : grid(10, 10), cellSize(cell_size), maxIterations(max_iter), currentIteration(0) {

    // Initialisation du Pattern Strategy par défaut (Règle de Conway)
    rule = std::make_unique<ConwayRule>();

    // Chargement de la grille à partir du fichier
    try {
        loadInitialGrid(filename);
    } catch (const std::exception& e) {
        std::cerr << "Attention: Impossible de charger la grille depuis le fichier '" << filename << "': " << e.what() << std::endl;
        std::cerr << "Démarrage avec une grille par défaut (10x10 vide)." << std::endl;
        // Si le chargement échoue, on redimensionne la grille par défaut
        grid = Grid(10, 10); 
    }
}

// --- LOGIQUE DE CHARGEMENT À PARTIR DU FICHIER ---

void GameOfLifeBase::loadInitialGrid(const std::string& filename) {
    std::ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        // Lance une exception si le fichier n'est pas trouvé ou ne peut être ouvert
        throw std::runtime_error("Impossible d'ouvrir le fichier de configuration : " + filename);
    }

    std::string line;
    std::vector<std::string> rows;
    
    // 1. Lecture de toutes les lignes pour déterminer la hauteur et la largeur
    while (std::getline(inputFile, line)) {
        // Ajoute seulement les lignes non vides
        if (!line.empty()) {
            rows.push_back(line);
        }
    }

    if (rows.empty()) {
        throw std::runtime_error("Le fichier de configuration est vide.");
    }

    const int H = rows.size();
    const int W = rows[0].length(); // La largeur est déterminée par la première ligne

    // 2. Redimensionnement de la grille
    grid = Grid(W, H); 

    // 3. Lecture des données et initialisation des cellules
    for (int y = 0; y < H; ++y) {
        const std::string& currentRow = rows[y];
        
        // Parcourt les colonnes
        for (int x = 0; x < W && x < currentRow.length(); ++x) {
            // Si le caractère est '1', la cellule est définie comme vivante
            if (currentRow[x] == '1') {
                grid.setCellState(x, y, true);
            }
        }
    }
    
    std::cout << "Grille chargée depuis le fichier. Dimensions : " << W << "x" << H << std::endl;
}

// --- LOGIQUE DE JEU ---

void GameOfLifeBase::updateGeneration() {
    // Ne pas dépasser le nombre maximal d'itérations si défini
    if (maxIterations > 0 && currentIteration >= maxIterations) {
        return; 
    }

    // Utilisation du Pattern Strategy :
    // La grille se met à jour en utilisant la règle stockée (ConwayRule par défaut)
    // Cela nécessite que Grid ait une méthode nextGeneration(const RuleStrategy& rule)
    grid.nextGeneration(*rule);

    currentIteration++;
}

