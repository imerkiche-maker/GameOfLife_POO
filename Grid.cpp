#include "Grid.h"
#include "AliveState.h"
#include "DeadState.h"
#include "RuleStrategy.h"
#include <vector>
#include <memory>
#include <utility> // Nécessaire pour std::move (dans les usages de setCellState)

// Constructeur de la Grille (taille et initialisation des cellules)
Grid::Grid(int w, int h) : width(w), height(h) {
    // Redimensionne et initialise le vecteur 2D de Cell.
    cells.resize(width, std::vector<Cell>(height));
}

// Constructeur de Copie (Règle des Cinq)
Grid::Grid(const Grid& other)
    : width(other.width), height(other.height) {

    // Copie profonde de toutes les cellules (qui utilisent Cell::Cell(const Cell&))
    cells.resize(width);
    for (int x = 0; x < width; ++x) {
        cells[x].resize(height);
        for (int y = 0; y < height; ++y) {
            cells[x][y] = other.cells[x][y];
        }
    }
}

// Opérateur d'Affectation (Règle des Cinq)
Grid& Grid::operator=(const Grid& other) {
    if (this != &other) {
        width = other.width;
        height = other.height;

        // Copie profonde des cellules (qui utilisent Cell::operator=)
        cells.resize(width);
        for (int x = 0; x < width; ++x) {
            cells[x].resize(height);
            for (int y = 0; y < height; ++y) {
                cells[x][y] = other.cells[x][y];
            }
        }
    }
    return *this;
}

// Opérateur de Comparaison (Nécessaire pour le test unitaire)
bool Grid::operator==(const Grid& other) const {
    if (width != other.width || height != other.height) {
        return false;
    }

    // Compare l'état de chaque cellule
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            // isAlive() délègue à l'objet CellState
            if (cells[x][y].isAlive() != other.cells[x][y].isAlive()) {
                return false;
            }
        }
    }
    return true;
}

// Méthode pour configurer facilement l'état d'une cellule (pour l'initialisation et les tests)
void Grid::setCellState(int x, int y, bool isAlive) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        if (isAlive) {
            // Utilise setState pour remplacer l'ancien état par un nouvel AliveState
            cells[x][y].setState(std::make_unique<AliveState>());
        } else {
            // Remplace l'ancien état par un nouvel DeadState
            cells[x][y].setState(std::make_unique<DeadState>());
        }
    }
}

// Implémentation de nextGeneration (Pattern Strategy)
void Grid::nextGeneration(const RuleStrategy& rule) {
    // 1. Crée une copie profonde pour la grille suivante
    Grid nextGen(*this);

    // 2. Délègue tout le calcul à l'objet Stratégie !
    // La règle (ConwayRule) lit l'état actuel (*this) et écrit dans nextGen
    rule.calculateNextGeneration(*this, nextGen);

    // 3. Applique la grille calculée
    *this = nextGen;
}

// Méthode utilitaire pour compter les voisins vivants
int Grid::countLiveNeighbors(int cx, int cy) const {
    int liveCount = 0;
    const int W = width;  // La largeur de la grille
    const int H = height; // La hauteur de la grille

    // Itère sur la fenêtre 3x3 autour de la cellule (cx, cy)
    for (int x_offset = -1; x_offset <= 1; ++x_offset) {
        for (int y_offset = -1; y_offset <= 1; ++y_offset) {

            // Ne pas compter la cellule elle-même
            if (x_offset == 0 && y_offset == 0) {
                continue;
            }

            // --- DEBUT DE LA MODIFICATION TORIQUE ---

            int nx_raw = cx + x_offset;
            int ny_raw = cy + y_offset;

            // Appliquer l'opérateur modulo pour l'enroulement (wrap-around).
            // La formule (x % W + W) % W gère correctement les résultats négatifs
            // qui peuvent survenir lorsque l'on va de 0 à -1.
            int nx = (nx_raw % W + W) % W;
            int ny = (ny_raw % H + H) % H;

            // --- FIN DE LA MODIFICATION TORIQUE ---

            // Il n'y a plus besoin de vérifier les limites, car elles sont gérées par le modulo.

            if (cells[nx][ny].isAlive()) { // Délégation à Cell::isAlive()
                liveCount++;
            }
        }
    }
    return liveCount;
}