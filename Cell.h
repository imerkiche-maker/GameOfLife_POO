//
// Created by imerk on 03/12/2025.
//

#ifndef GAMEOFLIFE_V7_CELL_H
#define GAMEOFLIFE_V7_CELL_H



#pragma once
#include "CellState.h" // Inclus les définitions des états
#include <memory>

class Cell {
private:
    // Cœur de la correction : le pointeur intelligent vers l'état
    std::unique_ptr<CellState> state;

public:
    Cell(bool initial_alive = false); // Constructeur

    // Règle des Cinq (nécessaire à cause du unique_ptr)
    Cell(const Cell& other);
    Cell& operator=(const Cell& other);
    // Le destructeur (par défaut) et le constructeur de déplacement/opérateur
    // de déplacement (par défaut) sont gérés par unique_ptr

    // Délégation simple à l'objet d'état
    bool isAlive() const { return state->isAlive(); }

    // Délégation du calcul à l'objet d'état (Polymorphisme !)
    std::unique_ptr<CellState> calculateNextState(int liveNeighbors) const;

    // Pour appliquer le nouvel état calculé
    void setState(std::unique_ptr<CellState> newState);
};



#endif //GAMEOFLIFE_V7_CELL_H