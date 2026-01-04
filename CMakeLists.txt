# Configuration CMake pour le projet Saturne
cmake_minimum_required(VERSION 3.10)
project(Syst_logic CXX)

set(CMAKE_CXX_STANDARD 11)

# Fichiers sources communs (fonctions géométriques et création d'image BMP)
set(COMMON_SOURCES saturn.cpp image.cpp)

# Exécutable principal - génère saturn.bmp
add_executable(saturn main.cpp ${COMMON_SOURCES})
