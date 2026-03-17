//
// Created by imerk on 03/12/2025.
//

#ifndef GAMEOFLIFE_V7_RULESTRATEGY_H
#define GAMEOFLIFE_V7_RULESTRATEGY_H


#pragma once
#include <memory>
// Forward declarations pour éviter les dépendances circulaires
class Grid;
class Cell;

class RuleStrategy {
public:
    virtual ~RuleStrategy() = default;

    // La méthode qui contient l'algorithme complet pour calculer la prochaine génération.
    // Elle prend la grille actuelle (current) et met à jour la grille suivante (next).
    virtual void calculateNextGeneration(const Grid& current, Grid& next) const = 0;
};



#endif //GAMEOFLIFE_V7_RULESTRATEGY_H