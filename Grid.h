#pragma once
#include <vector>
#include <memory>
#include "Cell.h"
class RuleStrategy; // Déclaration anticipée

class Grid
{
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> cells;

public:
    // Constructeur de base (taille et initialisation)
    Grid(int w, int h); 

    // Règle des Cinq
    Grid(const Grid& other);
    Grid& operator=(const Grid& other);
    // Destructeur par défaut est suffisant

    // Opérateur de comparaison pour les tests
    bool operator==(const Grid& other) const;

    // Utilitaires et accesseurs
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
    // Accès aux cellules (nécessaire pour RuleStrategy)
    std::vector<std::vector<Cell>>& getCells() { return cells; }
    const std::vector<std::vector<Cell>>& getCells() const { return cells; }

    // Logique de jeu (Pattern Strategy)
    void nextGeneration(const RuleStrategy& rule);

    // Calcul de l'environnement
    int countLiveNeighbors(int x, int y) const;
    
    // Nouvelle méthode utilitaire pour configurer facilement l'état d'une cellule
    void setCellState(int x, int y, bool isAlive); 
};