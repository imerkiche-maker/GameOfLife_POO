//
// Created by imerk on 03/12/2025.
//

#include "GameOfLifeGraphic.h"
// Note: Dans un vrai projet, SFML devrait être lié via CMake

// Constantes pour SFML (simulées)
const sf::Color ALIVE_COLOR = sf::Color::White;
const sf::Color DEAD_COLOR = sf::Color::Black;
const sf::Color LINE_COLOR = sf::Color(50, 50, 50); // Gris foncé

GameOfLifeGraphic::GameOfLifeGraphic(const std::string& filename, int cell_size, int max_iter)
    : GameOfLifeBase(filename, cell_size, max_iter),
      window(sf::VideoMode(grid.getWidth() * cell_size, grid.getHeight() * cell_size), "Conway's Game of Life") {

    window.setFramerateLimit(10); // 10 générations par seconde
    std::cout << "Graphic mode configured. Cell size: " << cell_size << " pixels." << std::endl;
}

void GameOfLifeGraphic::drawGrid(sf::RenderWindow& window) const {
    sf::RectangleShape cellShape(sf::Vector2f(cellSize - 1, cellSize - 1)); // -1 pour la bordure

    for (int x = 0; x < grid.getWidth(); ++x) {
        for (int y = 0; y < grid.getHeight(); ++y) {

            // Positionnement
            cellShape.setPosition(x * cellSize, y * cellSize);

            // Couleur de l'état (Pattern State utilisé via isAlive())
            if (grid.getCells()[x][y].isAlive()) {
                cellShape.setFillColor(ALIVE_COLOR);
            } else {
                cellShape.setFillColor(DEAD_COLOR);
            }

            window.draw(cellShape);
        }
    }
}

void GameOfLifeGraphic::runSimulation() {

    while (window.isOpen() && currentIteration < maxIterations) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // --- Logique de la simulation ---
        updateGeneration(); // Avance la simulation (utilise RuleStrategy)

        // --- Rendu ---
        window.clear(DEAD_COLOR); // Efface l'écran (fond noir)
        drawGrid(window);
        window.display();

        currentIteration++;
    }

    if (currentIteration >= maxIterations) {
        std::cout << "Simulation finished after " << maxIterations << " generations." << std::endl;
    } else {
        std::cout << "Simulation closed by user." << std::endl;
    }
}