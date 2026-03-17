//
// Created by imerk on 03/12/2025.
//

#include "DeadState.h"
#include "AliveState.h"



std::unique_ptr<CellState> DeadState::calculateNextState(int liveNeighbors) const {
    // Règle de Naissance : Une cellule morte avec exactement 3 voisines vivantes devient vivante.
    if (liveNeighbors == 3) {
        // Retourne un nouvel objet AliveState
        return std::make_unique<AliveState>();
    }
    // Sinon, reste morte
    return std::make_unique<DeadState>();
}

bool DeadState::isAlive() const {
    return false;
}