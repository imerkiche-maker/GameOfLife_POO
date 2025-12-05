//
// Created by imerk on 03/12/2025.
//

#ifndef GAMEOFLIFE_GAMEOFLIFECONSOLE_H
#define GAMEOFLIFE_GAMEOFLIFECONSOLE_H


#pragma once
#include "GameOfLifeBase.h"
#include <string>

class GameOfLifeConsole : public GameOfLifeBase {
private:
    std::string outputDir;

    void saveGenerationToFile(int iteration) const;
    void printGenerationToConsole() const;

public:
    GameOfLifeConsole(const std::string& filename, const std::string& output_dir, int max_iter = 10);

    // Implémentation de la méthode virtuelle pure
    void runSimulation() override;
};

void GameOfLifeConsole::runSimulation() {
    std::cout << "Starting simulation for " << maxIterations << " generations..." << std::endl;

    for (int i = 0; i < maxIterations; ++i) {
        printGenerationToConsole();

        // <--- C'EST ICI QUE LA SAUVEGARDE EST FAITE POUR CHAQUE ÉTAPE --->
        saveGenerationToFile(i);

        // Passe à la prochaine génération
        updateGeneration();

        // ...
    }
    // ...
};
#endif //GAMEOFLIFE_GAMEOFLIFECONSOLE_H