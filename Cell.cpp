//
// Created by imerk on 03/12/2025.
//


#include "Cell.h"
#include "AliveState.h"
#include "DeadState.h"

// Constructeur
Cell::Cell(bool initial_alive) {
    if (initial_alive) {
        state = std::make_unique<AliveState>();
    } else {
        state = std::make_unique<DeadState>();
    }
}

// Constructeur de Copie (Règle des Cinq)
Cell::Cell(const Cell& other) {
    // Recrée l'état en fonction de l'état de l'autre cellule
    if (other.isAlive()) {
        state = std::make_unique<AliveState>();
    } else {
        state = std::make_unique<DeadState>();
    }
}

// Opérateur d'Affectation (Règle des Cinq)
Cell& Cell::operator=(const Cell& other) {
    if (this != &other) {
        // Similaire au constructeur de copie
        if (other.isAlive()) {
            state = std::make_unique<AliveState>();
        } else {
            state = std::make_unique<DeadState>();
        }
    }
    return *this;
}

// Délégation du calcul de l'état suivant
std::unique_ptr<CellState> Cell::calculateNextState(int liveNeighbors) const {
    return state->calculateNextState(liveNeighbors);
}

// Application du nouvel état
void Cell::setState(std::unique_ptr<CellState> newState) {
    state = std::move(newState);
}
