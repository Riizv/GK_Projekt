// funkcje do redukcji kolorw i tworzenia palet
#include "GK2026-Paleta.h"
#include "GK2026-Zmienne.h"
#include "GK2026-Funkcje.h"

static const int BAYER4[4][4] = {
    {  0,  8,  2, 10 },
    { 12,  4, 14,  6 },
    {  3, 11,  1,  9 },
    { 15,  7, 13,  5 }
};
void narzuconaV1()
{
    SDL_Color kolor;
    int R, G, B;
    int nowyR, nowyG, nowyB;
    for (int y=0; y<wysokosc/2; y++)
    {
        for (int x=0; x<szerokosc/2; x++)
        {
            kolor = getPixel(x,y);
            R = kolor.r;
            G = kolor.g;
            B = kolor.b;
            nowyR = R>>5;
            nowyG = G>>5;
            nowyB = B>>5;
            R = nowyR<<5;
            G = nowyG<<5;
            B = nowyB<<6;
            setPixel(x + szerokosc/2, y, R, G, B);
        }
    }
}

void narzuconaV2()
{
    SDL_Color kolor;
    int R, G, B;
    int nowyR, nowyG, nowyB;
    for (int y=0; y<wysokosc/2; y++)
    {
        for (int x=0; x<szerokosc/2; x++)
        {
            kolor = getPixel(x,y);
            R = kolor.r;
            G = kolor.g;
            B = kolor.b;
            nowyR = R>>5;
            nowyG = G>>5;
            nowyB = B>>6;
            R = nowyR*255.0/7.0;
            G = nowyG*255.0/7.0;
            B = nowyB*255.0/3.0;
            setPixel(x, y + wysokosc/2, R, G, B);
        }
    }
}

void narzuconaV3()
{
    SDL_Color kolor;
    int R, G, B;
    int nowyR, nowyG, nowyB;
    for (int y=0; y<wysokosc/2; y++)
    {
        for (int x=0; x<szerokosc/2; x++)
        {
            kolor = getPixel(x,y);
            R = kolor.r;
            G = kolor.g;
            B = kolor.b;
            nowyR = round(R*7.0/255.0);
            nowyG = round(G*7.0/255.0);
            nowyB = round(B*3.0/255.0);
            R = nowyR*255.0/7.0;
            G = nowyG*255.0/7.0;
            B = nowyB*255.0/3.0;
            setPixel(x + szerokosc/2, y + wysokosc/2, R, G, B);
        }
    }
}

Uint8 z24Kdo8K(SDL_Color kolor)
{
    int R=kolor.r, G=kolor.g, B=kolor.b;
    int nowyR = round(R*7.0/255.0);
    int nowyG = round(G*7.0/255.0);
    int nowyB = round(B*3.0/255.0);
    return (nowyR<<5) | (nowyG<<2) | (nowyB);
}

SDL_Color z8Kdo24K(Uint8 kolor8bit)
{
    SDL_Color kolor;
    int nowyR = (kolor8bit & 0b11100000) >> 5;
    int nowyG = (kolor8bit & 0b00011100) >> 2;
    int nowyB = (kolor8bit & 0b00000011);
    kolor.r = round(nowyR * 255.0 / 7.0);
    kolor.g = round(nowyG * 255.0 / 7.0);
    kolor.b = round(nowyB * 255.0 / 3.0);
    kolor.a = 255;
    return kolor;
}

Uint8 z24Kdo4K(SDL_Color kolor)
{
    int R = kolor.r;
    int G = kolor.g;
    int B = kolor.b;
    int nowyR = round(R * 3.0 / 255.0);
    int nowyG = round(G * 1.0 / 255.0);
    int nowyB = round(B * 1.0 / 255.0);
    return (Uint8)((nowyR << 2) | (nowyG << 1) | nowyB);
}

SDL_Color z4Kdo24K(Uint8 kolor4bit)
{
    SDL_Color kolor;
    int nowyR = (kolor4bit & 0b00001100) >> 2;
    int nowyG = (kolor4bit & 0b00000010) >> 1;
    int nowyB = (kolor4bit & 0b00000001);
    kolor.r = (Uint8)round(nowyR * 255.0 / 3.0);
    kolor.g = (Uint8)round(nowyG * 255.0 / 1.0);
    kolor.b = (Uint8)round(nowyB * 255.0 / 1.0);
    kolor.a = 255;
    return kolor;
}

Uint8 z24Kdo4KSzary(SDL_Color kolor)
{
    int Y = (int)(0.299 * kolor.r + 0.587 * kolor.g + 0.114 * kolor.b);
    return (Uint8)round(Y * 15.0 / 255.0);
}

SDL_Color z4Kdo24KSzary(Uint8 szary4bit)
{
    SDL_Color kolor;
    Uint8 val = (Uint8)round(szary4bit * 255.0 / 15.0);
    kolor.r = kolor.g = kolor.b = val;
    kolor.a = 255;
    return kolor;
}

void narysujPalete(int px, int py, SDL_Color pal[], int ilePaletKolorow, int rozmiarBloku, int kolumny)
{
    for (int k = 0; k < ilePaletKolorow; k++)
    {
        int x = (k % kolumny);
        int y = (k / kolumny);
        for (int xx = 0; xx < rozmiarBloku; xx++)
            for (int yy = 0; yy < rozmiarBloku; yy++)
                setPixel(x * rozmiarBloku + xx + px,
                         y * rozmiarBloku + yy + py,
                         pal[k].r, pal[k].g, pal[k].b);
    }
}

void paletaNarzucona()
{
    for (int y = 0; y < wysokosc / 2; y++)
        for (int x = 0; x < szerokosc / 2; x++)
        {
            SDL_Color kolor = getPixel(x, y);
            Uint8 k4 = z24Kdo4K(kolor);
            SDL_Color nowyKolor = z4Kdo24K(k4);
            setPixel(x + szerokosc / 2, y + wysokosc / 2,
                     nowyKolor.r, nowyKolor.g, nowyKolor.b);
        }
    for (int k = 0; k < 16; k++)
        paleta8k[k] = z4Kdo24K((Uint8)k);
    narysujPalete(0, 210, paleta8k, 16, 20, 8);
    SDL_UpdateWindowSurface(window);
}

void paletaNarzuconaSzara()
{
    for (int y = 0; y < wysokosc / 2; y++)
        for (int x = 0; x < szerokosc / 2; x++)
        {
            SDL_Color kolor = getPixel(x, y);
            Uint8 s4 = z24Kdo4KSzary(kolor);
            SDL_Color nowySzary = z4Kdo24KSzary(s4);
            setPixel(x + szerokosc / 2, y + wysokosc / 2,
                     nowySzary.r, nowySzary.g, nowySzary.b);
        }
    for (int k = 0; k < 16; k++)
        paleta8s[k] = z4Kdo24KSzary((Uint8)k);
    narysujPalete(0, 210, paleta8s, 16, 20, 8);
    SDL_UpdateWindowSurface(window);
}

bool porownajKolory(SDL_Color kolor1, SDL_Color kolor2)
{
    return (kolor1.r == kolor2.r &&
            kolor1.g == kolor2.g &&
            kolor1.b == kolor2.b);
}

int dodajKolor(SDL_Color kolor)
{
    int aktualnyKolor = ileKolorow;
    paleta8[aktualnyKolor] = kolor;
    if (ileKolorow < 16)
    {
        cout << aktualnyKolor << ": [";
        cout << (int)kolor.r << ", " << (int)kolor.g << ", " << (int)kolor.b;
        cout << "]" << endl;
    }
    ileKolorow++;
    return aktualnyKolor;
}

int sprawdzKolor(SDL_Color kolor)
{
    for (int k = 0; k < ileKolorow; k++)
        if (porownajKolory(kolor, paleta8[k]))
            return k;
    return dodajKolor(kolor);
}

void czyscPalete()
{
    for (int k = 0; k < ileKolorow; k++)
        paleta8[k] = {0, 0, 0, 255};
    ileKolorow = 0;
    for (int k=0;k<256;k++)
    {
        paleta8s[k] = {0,0,0};
        paleta8k[k] = {0,0,0};
    }
}

void paletaWykryta()
{
    czyscPalete();
    for (int y = 0; y < wysokosc / 2; y++)
        for (int x = 0; x < szerokosc / 2; x++)
        {
            SDL_Color kolor = getPixel(x, y);
            sprawdzKolor(kolor);
        }
    cout << endl << "ile kolorow: " << ileKolorow << endl;
    if (ileKolorow <= 16)
    {
        cout << "Paleta spelnia ograniczenia 4-bit / piksel" << endl;
        narysujPalete(0, 210, paleta8, ileKolorow, 20, 8);
    }
    else
        cout << "Paleta przekracza ograniczenia 4-bit / piksel" << endl;
    SDL_UpdateWindowSurface(window);
}

void paletaDedykowana()
{
    czyscPalete();
    paletaWykryta();
}

void paletaWykrytaSzara()
{
    czyscPalete();
    for (int y = 0; y < wysokosc / 2; y++)
        for (int x = 0; x < szerokosc / 2; x++)
        {
            SDL_Color kolor = getPixel(x, y);
            Uint8 s4 = z24Kdo4KSzary(kolor);
            SDL_Color szary = z4Kdo24KSzary(s4);
            sprawdzKolor(szary);
        }
    cout << endl << "ile odcieni szarosci: " << ileKolorow << endl;
    if (ileKolorow <= 16)
    {
        cout << "Paleta spelnia ograniczenia 4-bit / piksel" << endl;
        narysujPalete(0, 210, paleta8, ileKolorow, 20, 8);
    }
    else
        cout << "Paleta przekracza ograniczenia 4-bit / piksel" << endl;
    SDL_UpdateWindowSurface(window);
}

void paletaDedykowanaScala()
{
    czyscPalete();
    paletaWykrytaSzara();
}

void paletaNarzuconaSzaraBayer()
{
    for (int y = 0; y < wysokosc / 2; y++)
        for (int x = 0; x < szerokosc / 2; x++)
        {
            SDL_Color kolor = getPixel(x, y);
            int Y = (int)(0.299 * kolor.r + 0.587 * kolor.g + 0.114 * kolor.b);
            int prog = (int)(BAYER4[y % 4][x % 4] * 255.0 / 16.0);
            int Yd = Y + prog / 15 - 8;
            Yd = max(0, min(255, Yd));
            Uint8 s4 = (Uint8)round(Yd * 15.0 / 255.0);
            SDL_Color szary = z4Kdo24KSzary(s4);
            setPixel(x + szerokosc / 2, y + wysokosc / 2,
                     szary.r, szary.g, szary.b);
        }
    for (int k = 0; k < 16; k++)
        paleta8s[k] = z4Kdo24KSzary((Uint8)k);
    narysujPalete(0, 210, paleta8s, 16, 20, 8);
    SDL_UpdateWindowSurface(window);
}

void paletaNarzuconaKolorBayer()
{
    for (int y = 0; y < wysokosc / 2; y++)
        for (int x = 0; x < szerokosc / 2; x++)
        {
            SDL_Color kolor = getPixel(x, y);
            int bayer = BAYER4[y % 4][x % 4];
            int R = kolor.r + (int)((bayer / 16.0 - 0.5) * (255.0 / 3.0));
            int G = kolor.g + (int)((bayer / 16.0 - 0.5) * (255.0 / 1.0));
            int B = kolor.b + (int)((bayer / 16.0 - 0.5) * (255.0 / 1.0));
            R = max(0, min(255, R));
            G = max(0, min(255, G));
            B = max(0, min(255, B));
            SDL_Color mod = {(Uint8)R, (Uint8)G, (Uint8)B, 255};
            Uint8 k4 = z24Kdo4K(mod);
            SDL_Color wynik = z4Kdo24K(k4);
            setPixel(x + szerokosc / 2, y + wysokosc / 2,
                     wynik.r, wynik.g, wynik.b);
        }
    for (int k = 0; k < 16; k++)
        paleta8k[k] = z4Kdo24K((Uint8)k);
    narysujPalete(0, 210, paleta8k, 16, 20, 8);
    SDL_UpdateWindowSurface(window);
}
void narysujPalete3b(int px, int py, SDL_Color pal3b[]) {
    int x, y;
    for (int k=0; k<8; k++) {
        y = k / 32;
        x = k % 32;

        for (int xx=0; xx<40; xx++) {
            for (int yy=0; yy<40; yy++) {
                setPixel(x*40+xx+px, y*40+yy+py, pal3b[k].r, pal3b[k].g, pal3b[k].b);
            }
        }
    }
}