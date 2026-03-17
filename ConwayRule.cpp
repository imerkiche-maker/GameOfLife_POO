//
// Created by imerk on 03/12/2025.
//

#include "ConwayRule.h"
#include "Grid.h" // Accès aux méthodes de la grille (getWidth, countLiveNeighbors, etc.)
#include "Cell.h"

void ConwayRule::calculateNextGeneration(const Grid& current, Grid& next) const {
    for (int x = 0; x < current.getWidth(); ++x) {
        for (int y = 0; y < current.getHeight(); ++y) {

            // 1. Déléger le comptage de voisins à la Grille (sa responsabilité)
            int liveNeighbors = current.countLiveNeighbors(x, y);

            // 2. Déléger le calcul de l'état suivant à la Cellule (Pattern State !)
            // Nous obtenons le nouvel état SANS l'appliquer immédiatement.
            std::unique_ptr<CellState> newState =
                current.getCells()[x][y].calculateNextState(liveNeighbors);

            // 3. Appliquer le nouvel état à la grille SUIVANTE (next)
            next.getCells()[x][y].setState(std::move(newState));
        }
    }
}
