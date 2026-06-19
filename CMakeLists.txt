cmake_minimum_required(VERSION 4.1)
project(GK_Projekt)
set(CMAKE_CXX_STANDARD 20)
list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/sdl2")
find_package(SDL2 REQUIRED)

add_executable(GK_Projekt 
        GK2026-Projekt.cpp 
    GK2026-Funkcje.cpp 
    GK2026-MedianCut.cpp 
    GK2026-Paleta.cpp 
    GK2026-Pliki.cpp 
    GK2026-Zmienne.cpp
)
target_link_libraries(GK_Projekt PRIVATE SDL2::SDL2)
