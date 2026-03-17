//
// Created by imerk on 03/12/2025.
//

#ifndef GAMEOFLIFE_V7_DEADSTATE_H
#define GAMEOFLIFE_V7_DEADSTATE_H


#pragma once
#include "CellState.h"
#include "AliveState.h" // Déclaration anticipée nécessaire

class DeadState : public CellState {
public:
    bool isAlive() const override;
    std::unique_ptr<CellState> calculateNextState(int liveNeighbors) const override;
};


#endif //GAMEOFLIFE_V7_DEADSTATE_H