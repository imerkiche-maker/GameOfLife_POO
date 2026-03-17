//
// Created by imerk on 03/12/2025.
//

#ifndef GAMEOFLIFE_V7_CELLSTATE_H
#define GAMEOFLIFE_V7_CELLSTATE_H

#pragma once
#include <memory>

class CellState {
public:
    // Le destructeur virtuel est ESSENTIEL pour le polymorphisme
    virtual ~CellState() = default;

    // L'interface publique que toutes les classes d'état doivent implémenter
    virtual bool isAlive() const = 0;
    virtual std::unique_ptr<CellState> calculateNextState(int liveNeighbors) const = 0;
};


#endif //GAMEOFLIFE_V7_CELLSTATE_H