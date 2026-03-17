#include "TestSuite.h"
#include "Grid.h"
#include "ConwayRule.h"
#include "AliveState.h" // Pour inclure toutes les dépendances potentielles
#include "DeadState.h"  // Pour inclure toutes les dépendances potentielles
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <utility> // Nécessaire pour std::move si la grille l'utilise

// Initialisation des compteurs statiques
int TestSuite::test_count = 0;
int TestSuite::passed_count = 0;

// La fonction principale appelée par main.cpp
bool runAllUnitTests() {
    return TestSuite::runAll();
}

// Méthode utilitaire pour afficher les résultats
bool TestSuite::runTest(const std::string& name, bool condition) {
    test_count++;
    std::cout << "Running Test: " << name << " ... ";
    if (condition) {
        passed_count++;
        std::cout << "[PASSED]" << std::endl;
        return true;
    } else {
        std::cout << "[FAILED]" << std::endl;
        return false;
    }
}

// --- Le Test Spécifique : Blinker ---
bool TestSuite::test_blinker_pattern() {
    // Utilisation du Pattern Strategy
        ConwayRule rule;
        const int SIZE = 5;

        // --- 1. Définir l'état initial

        Grid initial(SIZE, SIZE);

        // Initialisation des cellules vivantes (Utilisation de setCellState)
        initial.setCellState(2, 1, true);
        initial.setCellState(2, 2, true);
        initial.setCellState(2, 3, true);

        // --- 2. Définir l'état non attendu après 1 itération

        Grid expected(SIZE, SIZE);
        expected.setCellState(1, 2, true);
        expected.setCellState(2, 2, true);
        expected.setCellState(3, 2, true);

        // --- 3. Exécuter l'itération ---
        // Utilisation de la méthode nextGeneration(rule) conforme au Pattern Strategy
        initial.nextGeneration(rule);

        std::cout << "\n--- Blinker Test Debug ---" << std::endl;
        for (int y = 0; y < SIZE; ++y) {
            for (int x = 0; x < SIZE; ++x) {
                std::cout << (initial.getCells()[x][y].isAlive() ? '1' : '0') << " ";
            }
            std::cout << std::endl;
        }
        std::cout << "--------------------------" << std::endl;

        // --- 4. Comparer le résultat ---
        // Utilisation de Grid::operator==
        bool result = (initial == expected);

        return runTest("Blinker Pattern (1 Iteration)", result);
    }

//Voici les implémentations complètes pour tester la stabilité des structures et le mouvement d'un planeur (Glider), en respectant la structure de votre TestSuite.

// Test de Stabilité (Structures Stables)

bool TestSuite::test_stability() {
    ConwayRule rule;
    const int SIZE = 4;
    Grid initial(SIZE, SIZE);

    // --- 1. Définir un Carré (Block) 2x2 ---
    // 0 0 0 0
    // 0 1 1 0
    // 0 1 1 0
    // 0 0 0 0
    initial.setCellState(1, 1, true);
    initial.setCellState(1, 2, true);
    initial.setCellState(2, 1, true);
    initial.setCellState(2, 2, true);

    // L'état attendu est identique à l'état initial
    Grid expected = initial;

    // --- 2. Exécuter l'itération ---
    initial.nextGeneration(rule);

    // --- 3. Comparer ---
    bool result = (initial == expected);
    return runTest("Stable Block Structure", result);
}
// Test du Planeur (Glider)

bool TestSuite::test_glider_pattern() {
    ConwayRule rule;
    const int SIZE = 6;
    Grid initial(SIZE, SIZE);

    // --- 1. État initial du Glider ---
    // . 1 .
    // . . 1
    // 1 1 1
    initial.setCellState(1, 0, true);
    initial.setCellState(2, 1, true);
    initial.setCellState(0, 2, true);
    initial.setCellState(1, 2, true);
    initial.setCellState(2, 2, true);

    // --- 2. État attendu après 4 itérations ---
    // Le motif doit être identique mais décalé de (x+1, y+1)
    Grid expected(SIZE, SIZE);
    expected.setCellState(2, 1, true);
    expected.setCellState(3, 2, true);
    expected.setCellState(1, 3, true);
    expected.setCellState(2, 3, true);
    expected.setCellState(3, 3, true);

    // --- 3. Exécuter 4 itérations ---
    for(int i = 0; i < 4; ++i) {
        initial.nextGeneration(rule);
    }

    // --- 4. Comparer ---
    bool result = (initial == expected);
    return runTest("Glider Pattern Movement (4 Iterations)", result);
}


// --- Fonction de Lancement Générale ---
bool TestSuite::runAll() {
    // Réinitialisation des compteurs
    test_count = 0;
    passed_count = 0;

    std::cout << "---------------------------------------" << std::endl;
    std::cout << "Starting Test Suite (Conway Rules)" << std::endl;
    std::cout << "---------------------------------------" << std::endl;

    // Lance tous les tests
    bool result_blinker = test_blinker_pattern();
    bool result_glider = test_glider_pattern();
    bool result_stability = test_stability();
    
    // Ajout des résultats des tests (même si non implémentés, ils doivent être lancés)
    (void)result_blinker;
    (void)result_glider;
    (void)result_stability;

    std::cout << "---------------------------------------" << std::endl;
    std::cout << "Total Tests: " << test_count << std::endl;
    std::cout << "Passed: " << passed_count << std::endl;
    std::cout << "Failed: " << (test_count - passed_count) << std::endl;
    std::cout << "---------------------------------------" << std::endl;

    // Retourne true si tous les tests ont réussi
    return (test_count == passed_count);
}
