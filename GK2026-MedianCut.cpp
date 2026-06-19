// metody do algorytmu kwantyzacji (MedianCut)
#include <algorithm>
#include "GK2026-MedianCut.h"
#include "GK2026-Zmienne.h"
#include "GK2026-Funkcje.h"
#include "GK2026-Paleta.h"

using namespace std;
// Temat 4 -> alfabet wejsciowy 4-bitowy -> 16 odcieni szarosci i 16 kolorow
// (2^GLEBIA_MEDIANCUT kubelkow/liesci rekurencji)
static const int GLEBIA_MEDIANCUT = 4;

void paletaMedianCutBW()
{
    ileKubelkow = 0;
    czyscPalete();
    SDL_Color kolor;
    int szary = 0;
    int numer  = 0;
    int indeks = 0;

    for (int y = 0; y<wysokosc/2; y++)
    {
        for (int x = 0; x<szerokosc/2; x++)
        {
            kolor = getPixel(x,y);
            szary = 0.299*kolor.r + 0.587*kolor.g + 0.114*kolor.b;
            obrazekS[numer] = szary;
            setPixel(x + szerokosc/2,y,szary,szary,szary);
            numer++;
        }
    }
    SDL_UpdateWindowSurface(window);

    MedianCutBW(0, numer-1, GLEBIA_MEDIANCUT);

    for (int y=0; y<wysokosc/2; y++) {
        for (int x=0; x<szerokosc/2; x++) {
            szary = getPixel(x + szerokosc/2, y).r;
            indeks = znajdzSasiadaBW(szary);
            setPixel(x + szerokosc/2, y + wysokosc/2,
                     paleta8s[indeks].r, paleta8s[indeks].g, paleta8s[indeks].b);
        }
    }
    narysujPalete(0, 210, paleta8s, ileKubelkow, 20, 8);
    SDL_UpdateWindowSurface(window);
}

void MedianCutBW(int start,int koniec,int iteracja)
{
    for (int i=0;i<iteracja;i++) cout<<" ";
    cout<<"start: " << start << ", koniec: " << koniec << ", iteracja: " << iteracja <<endl;

    if (iteracja > 0 && koniec > start)
    {
        sortujKubelek(start,koniec);

        for (int i=0;i<iteracja;i++) cout<<" ";
        cout<<"Dzielimy kubelek na poziomie " << iteracja << endl;

        int srodek = (start + koniec+1) / 2;
        MedianCutBW(start,srodek-1,iteracja-1);
        MedianCutBW(srodek,koniec,iteracja-1);
    }
    else
    {
        int sumaBW=0;
        for (int p=start;p<=koniec;p++)
        {
            sumaBW+=obrazekS[p];
        }
        Uint8 noweBW = sumaBW / (koniec+1-start);
        SDL_Color nowyKolor = {noweBW,noweBW,noweBW};
        paleta8s[ileKubelkow] = nowyKolor;

        cout<<"Kubelek "<<ileKubelkow<<": ";
        cout<<"(s: "<<start<<", k: "<<koniec<<", e:"<<(koniec+1-start)<<")";
        cout<<endl;
        cout<<"Kolor "<<ileKubelkow<<": ("<<(int)nowyKolor.r<<",";
        cout<<(int)nowyKolor.g<<","<<(int)nowyKolor.b<<")"<<endl;
        ileKubelkow++;
    }
}

void sortujKubelek(int start,int koniec)
{
    std::sort(obrazekS + start, obrazekS + koniec + 1);
}

int znajdzSasiadaBW(Uint8 wartosc)
{
    int minimum=999;
    int indexMinimum=0;
    int odleglosc=0;
    for (int i=0;i<ileKubelkow;i++)
    {
        odleglosc=abs(wartosc-paleta8s[i].r);
        if (odleglosc<minimum)
        {
            minimum=odleglosc;
            indexMinimum=i;
        }
    }
    return indexMinimum;
}

void paletaMedianCut()
{
    ileKubelkow = 0;
    ileKolorow = 0;
    czyscPalete();
    SDL_Color kolor;
    int numer = 0;
    int indeks = 0;

    for (int y=0; y<wysokosc/2; y++) {
        for (int x=0; x<szerokosc/2; x++) {
            kolor = getPixel(x, y);
            obrazekK[numer] = {kolor.r, kolor.g, kolor.b};
            setPixel(x + szerokosc/2, y,
                     obrazekK[numer].r, obrazekK[numer].g, obrazekK[numer].b);
            numer++;
        }
    }
    SDL_UpdateWindowSurface(window);

    MedianCut(0, numer-1, GLEBIA_MEDIANCUT);

    for (int y=0; y<wysokosc/2; y++) {
        for (int x=0; x<szerokosc/2; x++) {
            kolor = getPixel(x, y);
            indeks = znajdzSasiada(kolor);
            setPixel(x + szerokosc/2, y + wysokosc/2,
                     paleta8k[indeks].r, paleta8k[indeks].g, paleta8k[indeks].b);
        }
    }
    narysujPalete(0, 210, paleta8k, ileKubelkow, 20, 8);
    SDL_UpdateWindowSurface(window);
}

void MedianCut(int start, int koniec, int iteracja) {
    for (int i=0; i<iteracja; i++) cout<<"  ";
    cout<<"start: "<<start<<", koniec: "<<koniec<<", iteracja:"<<iteracja<<endl;

    if (iteracja > 0 && koniec > start) {
        Uint8 sortowanie = najwiekszaRoznica(start, koniec);

        switch (sortowanie) {
        case 1: cout<<"sortujemy wedlug R"<<endl; break;
        case 2: cout<<"sortujemy wedlug G"<<endl; break;
        case 3: cout<<"sortujemy wedlug B"<<endl; break;
        }

        sortujKubelek(start, koniec, sortowanie);

        for (int i=0; i<iteracja; i++) cout<<"  ";
        cout<<"Dzielimy kubełek na poziomie "<<iteracja<<endl;

        int srodek = (start + koniec+1) / 2;

        MedianCut(start, srodek-1, iteracja-1);
        MedianCut(srodek, koniec, iteracja-1);

    } else {
        int sumaR = 0, sumaG = 0, sumaB = 0;
        for (int p=start; p<=koniec; p++) {
            sumaR += obrazekK[p].r;
            sumaG += obrazekK[p].g;
            sumaB += obrazekK[p].b;
        }
        int sredniaR = sumaR / (koniec+1 - start);
        int sredniaG = sumaG / (koniec+1 - start);
        int sredniaB = sumaB / (koniec+1 - start);

        SDL_Color nowyKolor = {(Uint8)sredniaR, (Uint8)sredniaG, (Uint8)sredniaB};
        paleta8k[ileKubelkow] = nowyKolor;

        cout<<"Kubelek "<<ileKubelkow<<": ";
        cout<<"(s:"<<start<<", k:"<<koniec<<", e:"<<(koniec+1 - start)<<")";
        cout<<endl;
        cout<<"Kolor "<<ileKubelkow<<": ("<<(int)nowyKolor.r<<",";
        cout<<(int)nowyKolor.g<<","<<(int)nowyKolor.b<<")"<<endl;
        ileKubelkow++;
    }
}

Uint8 najwiekszaRoznica(int start, int koniec) {
    int minR=start, minG=start, minB=start;
    int maxR=start, maxG=start, maxB=start;

    Uint8 roznica = 0;

    for (int i=start; i<=koniec; i++) {
        if (obrazekK[i].b < obrazekK[minB].b) minB=i;
        if (obrazekK[i].g < obrazekK[minG].g) minG=i;
        if (obrazekK[i].r < obrazekK[minR].r) minR=i;
        if (obrazekK[i].b > obrazekK[maxB].b) maxB=i;
        if (obrazekK[i].g > obrazekK[maxG].g) maxG=i;
        if (obrazekK[i].r > obrazekK[maxR].r) maxR=i;
    }
    int roznicaR = obrazekK[maxR].r - obrazekK[minR].r;
    int roznicaG = obrazekK[maxG].g - obrazekK[minG].g;
    int roznicaB = obrazekK[maxB].b - obrazekK[minB].b;
    cout<<"roznice: (R:"<<roznicaR<<", G:"<<roznicaG<<", B:"<<roznicaB<<")\n";
    int roznicaM = max(max(roznicaR, roznicaG), roznicaB);

    if (roznicaM == roznicaR)
        roznica = 1; //R
    else if (roznicaM == roznicaG)
        roznica = 2; //G
    else roznica = 3; //B
    return roznica;
}

void sortujKubelek(int start, int koniec, Uint8 sortowanie) {
    std::sort(obrazekK + start, obrazekK + koniec + 1,
        [sortowanie](const SDL_Color& a, const SDL_Color& b) {
            switch (sortowanie) {
                case 1: return a.r < b.r;
                case 2: return a.g < b.g;
                case 3: return a.b < b.b;
            }
            return false;
        });
}

int znajdzSasiada(SDL_Color kolor){
    int minimum = 999999;
    int indexMinimum = 0;

    SDL_Color kolorPaleta;
    float odleglosc;

    for (int i = 0; i < ileKubelkow; i++){

        kolorPaleta = paleta8k[i];
        odleglosc = sqrt((kolor.r - kolorPaleta.r)*(kolor.r - kolorPaleta.r) +
                          (kolor.g - kolorPaleta.g)*(kolor.g - kolorPaleta.g) +
                          (kolor.b - kolorPaleta.b)*(kolor.b - kolorPaleta.b));
        if (odleglosc < minimum){
            minimum = odleglosc;
            indexMinimum = i;
        }
    }
    return indexMinimum;
}