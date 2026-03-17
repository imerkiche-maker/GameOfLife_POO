# Spécifie la version minimale de CMake
cmake_minimum_required(VERSION 3.10)
project(GameOfLife CXX)

# Définit la norme C++ à utiliser
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_BUILD_TYPE Debug) # S'assurer que le type de construction est Debug

# ----------------------------------------------------
# 1. Configuration de SFML
# ----------------------------------------------------

# Chemin RACINE de SFML (CONFIRMÉ PAR LE SCREENSHOT)
set(SFML_ROOT "C:/Users/imerk/OneDrive/Documents/CESI/A2/POO/GameOfLife_v7/SFML")

# DÉFINITION EXPLICITE du chemin d'inclusion basé sur la structure du dossier
set(SFML_INCLUDE_DIR "${SFML_ROOT}/include")

# Indique à CMake de chercher les fichiers de configuration (.cmake)
set(CMAKE_PREFIX_PATH ${SFML_ROOT}/lib/cmake/SFML)

# Tente de trouver la bibliothèque SFML.
find_package(SFML 2.5 COMPONENTS system window graphics REQUIRED)

if (SFML_FOUND)
    message(STATUS "SFML 2.5+ successfully found.")
    message(STATUS "SFML Include Path being used: ${SFML_INCLUDE_DIR}")
    # Ajout d'une vérification des variables de librairies trouvées (pour diagnostic)
    message(STATUS "SFML Graphics Library found at: ${SFML_GRAPHICS_LIBRARY}")
else()
    message(FATAL_ERROR "SFML not found. Le chemin CMAKE_PREFIX_PATH est incorrect, ou la version MinGW n'est pas la bonne.")
endif()

# ----------------------------------------------------
# 2. Définition des Sources et de l'Exécutable
# ----------------------------------------------------

set(SOURCES
        main.cpp
        Grid.cpp Cell.cpp
        AliveState.cpp DeadState.cpp CellState.cpp
        ConwayRule.cpp RuleStrategy.cpp
        GameOfLifeBase.cpp
        GameOfLifeConsole.cpp
        GameOfLifeGraphic.cpp
        TestSuite.cpp
)

add_executable(game_of_life ${SOURCES})

# ----------------------------------------------------
# 3. Liaison de l'Exécutable à SFML (Méthode Manuelle/Ancienne Fiable)
# ----------------------------------------------------

# Définition EXPLICITE du chemin de la librairie (le dossier qui contient les .a)
set(SFML_LIBRARY_DIR "${SFML_ROOT}/lib")

# 3a. Inclusion des chemins d'en-tête
target_include_directories(game_of_life PUBLIC ${SFML_INCLUDE_DIR})

# 3b. AJOUT du chemin de la librairie au lieur (CORRECTION CLÉ)
target_link_directories(game_of_life PUBLIC ${SFML_LIBRARY_DIR})

# 3c. Liaison EXPLICITE aux librairies SFML MinGW Debug (-d) et aux dépendances système
target_link_libraries(game_of_life PUBLIC
        # Librairies SFML spécifiques au mode MinGW Debug (-d)
        sfml-graphics-d
        sfml-window-d
        sfml-system-d

        # Dépendances système SFML requises par le lieur MinGW
        opengl32
        winmm
        gdi32
        freetype
)

# ----------------------------------------------------
# 4. Copie des DLLs (SFML et MinGW) APRES la construction
# C'est la meilleure méthode pour résoudre l'erreur 0xC0000135
# ----------------------------------------------------

# --- Copie des DLL SFML ---
if (WIN32 AND EXISTS "${SFML_ROOT}/bin")
    # On cherche les DLLs de SFML (qui peuvent être sfml-*-2.dll ou sfml-*-d-2.dll si vous utilisez les versions Debug)
    file(GLOB SFML_DLLS "${SFML_ROOT}/bin/*.dll")

    add_custom_command(TARGET game_of_life POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${SFML_DLLS} $<TARGET_FILE_DIR:game_of_life>
    )
endif()

# --- Copie des DLL MinGW ---
if (MINGW)
    # Récupère le chemin du dossier 'bin' du compilateur MinGW actuellement utilisé
    get_filename_component(MINGW_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)

    add_custom_command(TARGET game_of_life POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MINGW_BIN}/libgcc_s_seh-1.dll"
            "${MINGW_BIN}/libstdc++-6.dll"
            "${MINGW_BIN}/libwinpthread-1.dll"
            $<TARGET_FILE_DIR:game_of_life>
    )
endif()