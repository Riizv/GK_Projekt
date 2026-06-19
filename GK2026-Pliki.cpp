// funkcje do operacji na plikach
#include "GK2026-Funkcje.h"
#include "GK2026-Zmienne.h"
#include "GK2026-Paleta.h"
#include "GK2026-MedianCut.h"
#include "GK2026-Pliki.h"

// ============================================================
// Wersja v0 - poprawka: brakowalo ios::binary, operator<< na
// strumieniu tekstowym moze przekrecic bajty (np. translacja
// CRLF), wiec dane binarne trzeba zawsze otwierac w trybie binarnym.
// ============================================================
void zapiszPlikv0()
{
    SDL_Color kolor;
    Uint16 szerokoscObrazka = szerokosc/2;
    Uint16 wysokoscObrazka = wysokosc/2;
    Uint8 ileBitow = 24;
 
    std::cout << "Zapisujemy plik 'obraz.bin' uzywajac operatora <<" << std::endl;
    ofstream wyjscie("obraz.bin", ios::binary);   // <- dodane ios::binary
 
    wyjscie<<"KCh";
    wyjscie<<(Uint8)(szerokoscObrazka)<<(Uint8)(szerokoscObrazka>>8);
    wyjscie<<(Uint8)(wysokoscObrazka)<<(Uint8)(wysokoscObrazka>>8);
    wyjscie<<ileBitow;
 
    for (int y=0; y<wysokoscObrazka; y++)
    {
        for (int x=0; x<szerokoscObrazka; x++)
        {
            kolor = getPixel(x, y);
            wyjscie<<kolor.r<<kolor.g<<kolor.b;
        }
    }
    wyjscie.close();
 
    SDL_UpdateWindowSurface(window);
}
 
// ============================================================
// 24-bit RGB (surowy, bez kwantyzacji) - format referencyjny
// ============================================================
void zapiszPlik()
{
    SDL_Color kolor;
    Uint16 szerokoscObrazka = szerokosc/2;
    Uint16 wysokoscObrazka = wysokosc/2;
    Uint8 ileBitow = 24;
    char identyfikator[] = "RG";   // <- zmienione z "KC": odrebny identyfikator od formatu 8-bit
 
    std::cout << "Zapisujemy plik 'obrazRGB.bin' uzywajac metody write()" << std::endl;
    ofstream wyjscie("obrazRGB.bin", ios::binary);
    wyjscie.write((char*)&identyfikator, sizeof(char)*2);
    wyjscie.write((char*)&szerokoscObrazka, sizeof(Uint16));
    wyjscie.write((char*)&wysokoscObrazka, sizeof(Uint16));
    wyjscie.write((char*)&ileBitow, sizeof(Uint8));
 
    for (int y=0; y<wysokoscObrazka; y++)
    {
        for (int x=0; x<szerokoscObrazka; x++)
        {
            kolor = getPixel(x, y);
            wyjscie.write((char*)&kolor, sizeof(Uint8) * 3);
        }
    }
 
    wyjscie.close();
    SDL_UpdateWindowSurface(window);
}
 
void odczytajPlik()
{
    SDL_Color kolor;
    Uint16 szerokoscObrazka = 0;
    Uint16 wysokoscObrazka = 0;
    Uint8 ileBitow = 0;
    char identyfikator[] = "  ";
 
    cout << "Odczytujemy plik 'obrazRGB.bin' uzywajac metody read()" << endl;
 
    ifstream wejscie("obrazRGB.bin", ios::binary);
    wejscie.read((char*)&identyfikator, sizeof(char) * 2);
    wejscie.read((char*)&szerokoscObrazka, sizeof(Uint16));
    wejscie.read((char*)&wysokoscObrazka, sizeof(Uint16));
    wejscie.read((char*)&ileBitow, sizeof(Uint8));
 
    cout << "id: "        << identyfikator    << endl;
    cout << "szerokosc: " << szerokoscObrazka  << endl;
    cout << "wysokosc: "  << wysokoscObrazka   << endl;
    cout << "ile bitow: " << (int)ileBitow     << endl;
 
    for (int y = 0; y < wysokoscObrazka; y++) {
        for (int x = 0; x < szerokoscObrazka; x++) {
            wejscie.read((char*)&kolor, sizeof(Uint8) * 3);
            setPixel(x + (szerokosc / 2), y, kolor.r, kolor.g, kolor.b);
        }
    }
 
    SDL_UpdateWindowSurface(window);
}
 
// ============================================================
// 8-bit (paleta narzucona, 256 kolorow) - 1 bajt/piksel,
// bez pakowania bitowego (8 bitow = pelny bajt, wiec nie trzeba)
// ============================================================
void zapiszPlik8()
{
    SDL_Color kolor;
    Uint8 kolor8bit;
    Uint16 szerokoscObrazka = szerokosc/2;
    Uint16 wysokoscObrazka = wysokosc/2;
    Uint8 ileBitow = 8;
    char identyfikator[] = "08";   // <- zmienione z "KC": odrebny identyfikator
 
    cout<<"Zapisujemy plik 'obraz8.bin' uzywajac metody write()"<<endl;
    ofstream wyjscie("obraz8.bin", ios::binary);
    wyjscie.write((char*)&identyfikator, sizeof(char)*2);
    wyjscie.write((char*)&szerokoscObrazka, sizeof(Uint16));
    wyjscie.write((char*)&wysokoscObrazka, sizeof(Uint16));
    wyjscie.write((char*)&ileBitow, sizeof(Uint8));
 
    for (int y=0; y<wysokoscObrazka; y++) {
        for (int x=0; x<szerokoscObrazka; x++) {
            kolor = getPixel(x, y);
            kolor8bit = z24Kdo8K(kolor);
            wyjscie.write((char*)&kolor8bit, sizeof(Uint8));
        }
    }
 
    wyjscie.close();
    SDL_UpdateWindowSurface(window);
}
 
void odczytajPlik8()
{
    SDL_Color kolor;
    Uint8 kolor8bit = 0;
    Uint16 szerokoscObrazka = 0;
    Uint16 wysokoscObrazka = 0;
    Uint8 ileBitow = 0;
    char identyfikator[] = "  ";
 
    cout<<"Odczytujemy plik 'obraz8.bin' uzywajac metody read()"<<endl;
 
    ifstream wejscie("obraz8.bin", ios::binary);
 
    wejscie.read((char*)&identyfikator, sizeof(char)*2);
    wejscie.read((char*)&szerokoscObrazka, sizeof(Uint16));
    wejscie.read((char*)&wysokoscObrazka, sizeof(Uint16));
    wejscie.read((char*)&ileBitow, sizeof(Uint8));
 
    cout<<"id: "<<identyfikator<<endl;
    cout<<"szerokosc: "<<szerokoscObrazka<<endl;
    cout<<"wysokosc: "<<wysokoscObrazka<<endl;
    cout<<"ile bitow: "<<(int)ileBitow<<endl;
 
    for (int y=0; y<wysokoscObrazka; y++) {
        for (int x=0; x<szerokoscObrazka; x++) {
            wejscie.read((char*)&kolor8bit, sizeof(Uint8));
            kolor = z8Kdo24K(kolor8bit);
            setPixel(x+(szerokosc/2), y, kolor.r, kolor.g, kolor.b);
        }
    }
 
    SDL_UpdateWindowSurface(window);
}
 
// ============================================================
// 4-bit (paleta narzucona, RGB 2-1-1, 16 kolorow) - Temat 4
//
// Realizuje DWA wymagania z dzisiejszych zajec jednoczesnie:
// 1) pakowanie bitowe: 8 pikseli (A..H) zapisanych jako 4 bajty,
//    bajt nr "bit" zawiera bit "bit" indeksu kazdego z 8 pikseli
//    (A w najstarszym bicie bajtu, H w najmlodszym)
// 2) kolejnosc zbierania danych w pionowych paskach o szerokosci
//    8 pikseli (najpierw caly pasek kolumn 0-7 wiersz po wierszu,
//    potem pasek kolumn 8-15, itd.) - zweryfikowane na tabelce
//    z przykladu 24x16 (wartosc 128 zaczyna sie dokladnie przy
//    kolumnie 8, wierszu 0)
// ============================================================
void zapiszPlik4()
{
    SDL_Color kolor;
    Uint16 szerokoscObrazka = szerokosc/2;
    Uint16 wysokoscObrazka = wysokosc/2;
    Uint8 ileBitow = 4;
    char identyfikator[] = "KC";
 
    cout<<"Zapisujemy plik 'obraz4.bin' (4-bit, pakowanie bitowe)"<<endl;
    ofstream wyjscie("obraz4.bin", ios::binary);
    wyjscie.write((char*)&identyfikator, sizeof(char)*2);
    wyjscie.write((char*)&szerokoscObrazka, sizeof(Uint16));
    wyjscie.write((char*)&wysokoscObrazka, sizeof(Uint16));
    wyjscie.write((char*)&ileBitow, sizeof(Uint8));
 
    // zakladamy, ze szerokoscObrazka jest wielokrotnoscia 8
    // (typowe dla obrazow testowych w tym projekcie)
    Uint8 indeksy[8];
    for (int s = 0; s < szerokoscObrazka / 8; s++)        // kolejne paski szer. 8px
    {
        for (int y = 0; y < wysokoscObrazka; y++)          // wiersz w obrebie paska
        {
            for (int p = 0; p < 8; p++)                    // 8 pikseli bloku (A..H)
            {
                kolor = getPixel(s*8 + p, y);
                indeksy[p] = z24Kdo4K(kolor);               // 0..15
            }
 
            for (int bit = 0; bit < ileBitow; bit++)        // 4 bajty na blok
            {
                Uint8 bajt = 0;
                for (int p = 0; p < 8; p++)
                    bajt |= ((indeksy[p] >> bit) & 1) << (7 - p); // A=MSB, H=LSB
                wyjscie.write((char*)&bajt, sizeof(Uint8));
            }
        }
    }
 
    wyjscie.close();
    SDL_UpdateWindowSurface(window);
}
 
void odczytajPlik4()
{
    Uint16 szerokoscObrazka = 0;
    Uint16 wysokoscObrazka = 0;
    Uint8 ileBitow = 0;
    char identyfikator[] = "  ";
 
    cout<<"Odczytujemy plik 'obraz4.bin'"<<endl;
    ifstream wejscie("obraz4.bin", ios::binary);
    wejscie.read((char*)&identyfikator, sizeof(char)*2);
    wejscie.read((char*)&szerokoscObrazka, sizeof(Uint16));
    wejscie.read((char*)&wysokoscObrazka, sizeof(Uint16));
    wejscie.read((char*)&ileBitow, sizeof(Uint8));
 
    cout<<"id: "<<identyfikator<<endl;
    cout<<"szerokosc: "<<szerokoscObrazka<<endl;
    cout<<"wysokosc: "<<wysokoscObrazka<<endl;
    cout<<"ile bitow: "<<(int)ileBitow<<endl;
 
    Uint8 indeksy[8];
    for (int s = 0; s < szerokoscObrazka / 8; s++)
    {
        for (int y = 0; y < wysokoscObrazka; y++)
        {
            for (int p = 0; p < 8; p++) indeksy[p] = 0;
 
            for (int bit = 0; bit < ileBitow; bit++)
            {
                Uint8 bajt = 0;
                wejscie.read((char*)&bajt, sizeof(Uint8));
                for (int p = 0; p < 8; p++)
                {
                    Uint8 b = (bajt >> (7 - p)) & 1;
                    indeksy[p] |= b << bit;
                }
            }
 
            for (int p = 0; p < 8; p++)
            {
                SDL_Color kolor = z4Kdo24K(indeksy[p]);
                setPixel(s*8 + p + (szerokosc/2), y, kolor.r, kolor.g, kolor.b);
            }
        }
    }
 
    SDL_UpdateWindowSurface(window);
}