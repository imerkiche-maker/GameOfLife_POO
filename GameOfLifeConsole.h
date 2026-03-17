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
#endif //GAMEOFLIFE_GAMEOFLIFECONSOLE_H