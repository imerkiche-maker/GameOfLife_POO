//
// Created by imerk on 03/12/2025.
//

#include "GameOfLifeConsole.h"
#include <fstream>
#include <iomanip>
#include <chrono>
#include <thread>
#include <sstream>

// Les autres fichiers inclus (Grid.hpp, etc.) sont implicitement inclus via GameOfLifeBase.hpp

GameOfLifeConsole::GameOfLifeConsole(const std::string& filename, const std::string& output_dir, int max_iter)
    : GameOfLifeBase(filename, 1, max_iter), outputDir(output_dir) {
    // Dans ce mode, cellSize est mis à 1 (pas utilisé)
    std::cout << "Console mode configured. Max iterations: " << max_iter << std::endl;
}

void GameOfLifeConsole::printGenerationToConsole() const {
    std::cout << "\n--- Generation " << currentIteration << " ---" << std::endl;
    for (int y = 0; y < grid.getHeight(); ++y) {
        for (int x = 0; x < grid.getWidth(); ++x) {
            // Affiche '#' pour vivant, '.' pour mort
            std::cout << (grid.getCells()[x][y].isAlive() ? '1' : '0') << " ";
        }
        std::cout << std::endl;
    }
}

void GameOfLifeConsole::saveGenerationToFile(int iteration) const {
    // Création d'un nom de fichier unique pour chaque génération
    std::stringstream filename_ss;
    filename_ss << outputDir << "/gen_" << std::setw(4) << std::setfill('0') << iteration << ".txt";
    std::string fullPath = filename_ss.str();

    std::ofstream outfile(fullPath);
    if (!outfile.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << fullPath << std::endl;
        return;
    }

    // Écrit l'état de la grille dans le fichier
    for (int y = 0; y < grid.getHeight(); ++y) {
        for (int x = 0; x < grid.getWidth(); ++x) {
            outfile << (grid.getCells()[x][y].isAlive() ? '1' : '0');
        }
        outfile << "\n";
    }
    std::cout << "Saved to " << fullPath << std::endl;
}

void GameOfLifeConsole::runSimulation() {
    std::cout << "Starting simulation for " << maxIterations << " generations..." << std::endl;

    for (int i = 0; i < maxIterations; ++i) {
        printGenerationToConsole();
        saveGenerationToFile(i); // Sauvegarde l'état initial (G0) puis les suivants.

        // Passe à la prochaine génération
        updateGeneration();

        // Ajout d'une petite pause pour observer le changement
        std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    }
    printGenerationToConsole(); // Afficher la dernière génération (G_N)
    std::cout << "Simulation finished after " << maxIterations << " generations." << std::endl;
}

void GameOfLifeConsole::saveGenerationToFile(int iteration) const {
    // Création d'un nom de fichier unique pour chaque génération
    std::stringstream filename_ss;
    filename_ss << outputDir << "/gen_" << std::setw(4) << std::setfill('0') << iteration << ".txt";
    std::string fullPath = filename_ss.str();

    std::ofstream outfile(fullPath);
    // ... (Logique pour écrire la grille)

    // ...
}