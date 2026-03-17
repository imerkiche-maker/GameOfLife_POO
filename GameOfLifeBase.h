//
// Created by imerk on 03/12/2025.
//

#ifndef GAMEOFLIFE_V7_GAMEOFLIFEBASE_H
#define GAMEOFLIFE_V7_GAMEOFLIFEBASE_H


// GameOfLifeBase.hpp (Extrait)

#pragma once
#include "Grid.h"
#include "RuleStrategy.h"
#include "ConwayRule.h" // Pour l'initialisation par défaut
#include <memory>
#include <string>
#include <iostream>

class GameOfLifeBase {
protected:
    Grid grid;
    int cellSize; // Utile pour le mode graphique
    int maxIterations;
    int currentIteration;

    // Pattern Strategy : le jeu possède SA règle
    std::unique_ptr<RuleStrategy> rule;

    // Méthode abstraite pour le chargement (simulée ici)
    void loadInitialGrid(const std::string& filename);

public:
    // Constructeur : charge la grille et initialise la règle (par défaut : Conway)
    GameOfLifeBase(const std::string& filename, int cell_size, int max_iter);
    virtual ~GameOfLifeBase() = default;

    // Logique principale : utilise la règle stockée pour passer à la génération suivante
    void updateGeneration();

    // Méthode abstraite/virtuelle pure pour l'affichage/l'exécution spécifique au mode
    virtual void runSimulation() = 0;
};



#endif //GAMEOFLIFE_V7_GAMEOFLIFEBASE_H