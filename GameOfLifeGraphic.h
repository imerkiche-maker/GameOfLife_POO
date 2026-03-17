//
// Created by imerk on 03/12/2025.
//

#ifndef GAMEOFLIFE_GAMEOFLIFEGRAPHIC_H
#define GAMEOFLIFE_GAMEOFLIFEGRAPHIC_H


#pragma once // ordonne au programme de lire une unique fois ce programme
#include "GameOfLifeBase.h"
#include <SFML/Graphics.hpp> // Dépendance SFML simulée

class GameOfLifeGraphic : public GameOfLifeBase {
private:
    // Fenêtre SFML
    sf::RenderWindow window;

    void drawGrid(sf::RenderWindow& window) const;

public:
    GameOfLifeGraphic(const std::string& filename, int cell_size = 10, int max_iter = 1000);

    // Implémentation de la méthode virtuelle pure
    void runSimulation() override;
};


#endif //GAMEOFLIFE_GAMEOFLIFEGRAPHIC_H