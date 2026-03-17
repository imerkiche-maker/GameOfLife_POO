#include <iostream>
#include <stdexcept>
#include <string>

// Classes de jeu
#include "GameOfLifeConsole.h"
#include "GameOfLifeGraphic.h"

// Fonction de test (à implémenter séparément)
bool runAllUnitTests();

int main(int argc, char* argv[]) {
    // --- 1. Vérification des arguments de base ---
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0]
                  << " <input_file> <mode> [output_dir | test_param]" << std::endl;
        std::cerr << "Modes: console, graphic, test" << std::endl;
        return 1;
    }

    try {
        std::string inputFile = argv[1];
        std::string mode = argv[2];

        // --- 2. Lancement des modes ---

        if (mode == "console") {
            // Le mode console nécessite le chemin de sortie (argument 4)
            std::string outputDir = (argc > 3) ?
                argv[3] : inputFile + "_out";

            GameOfLifeConsole game(inputFile, outputDir);
            std::cout << "Starting Console Mode..." << std::endl;
            game.runSimulation();
        }

        else if (mode == "graphic") {
            GameOfLifeGraphic game(inputFile);
            std::cout << "Starting Graphic Mode (SFML)..." << std::endl;
            game.runSimulation();
        }

        else if (mode == "test") {
            // Le mode test ne nécessite pas de fichier d'entrée (argv[1] est ignoré)
            std::cout << "Starting Unit Tests..." << std::endl;

            if (runAllUnitTests()) {
                std::cout << "All unit tests PASSED successfully." << std::endl;
                return 0; // Succès
            } else {
                std::cerr << "Unit tests FAILED." << std::endl;
                return 1; // Échec
            }
        }

        else {
            throw std::runtime_error(
                "Invalid mode. Use 'console', 'graphic'.");
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
