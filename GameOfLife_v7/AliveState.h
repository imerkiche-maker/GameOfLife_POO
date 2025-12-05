//
// Created by imerk on 03/12/2025.
//

#ifndef GAMEOFLIFE_V7_ALIVESTATE_H
#define GAMEOFLIFE_V7_ALIVESTATE_H


#pragma once
#include "CellState.h"
#include "DeadState.h" // Déclaration anticipée nécessaire

class AliveState : public CellState {
public:
    bool isAlive() const override;
    std::unique_ptr<CellState> calculateNextState(int liveNeighbors) const override;
};



#endif //GAMEOFLIFE_V7_ALIVESTATE_H