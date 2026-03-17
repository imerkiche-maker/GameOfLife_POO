//
// Created by imerk on 03/12/2025.
//

#ifndef GAMEOFLIFE_V7_TESTSUITE_H
#define GAMEOFLIFE_V7_TESTSUITE_H


#pragma once
#include <string>
#include <iostream>

// Déclaration de la fonction principale appelée par le main.cpp
bool runAllUnitTests();

class TestSuite {
private:
    // Compteurs pour suivre l'état des tests
    static int test_count;
    static int passed_count;

    // Méthode générique pour un test simple
    static bool runTest(const std::string& name, bool condition);

    // --- Les fonctions de test spécifiques du Jeu de la Vie ---
    static bool test_blinker_pattern(); // Teste le clignotant
    static bool test_glider_pattern(); // Teste le planeur (Glider)
    static bool test_stability();      // Teste les structures stables

public:
    // Fonction qui lance tous les tests
    static bool runAll();
};



#endif //GAMEOFLIFE_V7_TESTSUITE_H