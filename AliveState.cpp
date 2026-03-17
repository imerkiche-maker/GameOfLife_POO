//
// Created by imerk on 03/12/2025.
//


#include "AliveState.h"
#include "DeadState.h"

bool AliveState::isAlive() const {
    return true;
}

std::unique_ptr<CellState> AliveState::calculateNextState(int liveNeighbors) const {
    // Règle de Survie/Mort :
    // Une cellule vivante possédant deux ou trois voisines vivantes reste vivante.
    if (liveNeighbors == 2 || liveNeighbors == 3) {
        return std::make_unique<AliveState>();
    }
    // Sinon, elle meurt.
    return std::make_unique<DeadState>();
}
