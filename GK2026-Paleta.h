// funkcje do redukcji kolor�w i tworzenia palet
#ifndef GK2026_PALETA_H_INCLUDED
#define GK2026_PALETA_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <SDL.h>
#include <iostream>
#include <cmath>
using namespace std;

void narzuconaV1();
void narzuconaV2();
void narzuconaV3();
Uint8 z24Kdo8K(SDL_Color kolor);
SDL_Color z8Kdo24K(Uint8 kolor8bit);
Uint8 z24Kdo4K(SDL_Color kolor);
Uint8 z24Kdo4KSzary(SDL_Color kolor);
SDL_Color z4Kdo24K(Uint8 kolor4bit);
SDL_Color z4Kdo24KSzary(Uint8 szary4bit);
void paletaNarzucona();
void paletaNarzuconaSzara();
void narysujPalete(int px, int py, SDL_Color pal[], int ilePaletKolorow, int rozmiarBloku, int kolumny);
int sprawdzKolor(SDL_Color kolor);
bool porownajKolory(SDL_Color kolor1, SDL_Color kolor2);
int dodajKolor(SDL_Color kolor);
void czyscPalete();
void paletaWykryta();
void paletaDedykowana();
void paletaWykrytaSzara();
void paletaDedykowanaScala();
void paletaNarzuconaSzaraBayer();
void paletaNarzuconaKolorBayer();
void narysujPalete3b(int px, int py, SDL_Color pal3b[]);
void narysujPalete(int px, int py, SDL_Color pal[], int ilePaletKolorow, int rozmiarBloku, int kolumny);
#endif // GK2026_PALETA_H_INCLUDED
