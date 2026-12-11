#pragma once
#include <vector>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include "stale.h"
#include "krater.h"

// rodzaj obiektu: zwykła kometa albo jeden z modeli planet
enum class typPlanety { KOMETA, ZIEMIA, MARS, JOWISZ };

class kometa
{
private:
    float promien;
    float x, y;
    float predkoscX, predkoscY;
    bool aktywna;
    float kat, obrot;
    sf::CircleShape ksztalt;
    std::vector<krater> kratery;
    typPlanety typ;

    void odswiez()
    {
        ksztalt.setPosition({x, y});

        float cx = x + promien;
        float cy = y + promien;
        float c = std::cos(kat);
        float s = std::sin(kat);
        for (auto &k : kratery)
        {
            float rx = k.dx * c - k.dy * s;
            float ry = k.dx * s + k.dy * c;
            k.ksztalt.setPosition({cx + rx - k.promien, cy + ry - k.promien});
        }
    }

public:
    kometa(float promien, typPlanety typ = typPlanety::KOMETA)
        : promien(promien), x(0.f), y(0.f), predkoscX(0.f), predkoscY(0.f),
          aktywna(false), kat(0.f), obrot(0.f), ksztalt(promien)
    {
        sf::Color kolorCiala;
        sf::Color ciemny; // kolor "kraterów" (na planetach to lądy, plamy itp.)

        if (typ == typPlanety::ZIEMIA)
        {
            // ziemia: niebieska, kratery to zielone lądy
            kolorCiala = sf::Color(40, 100, 200);
            ciemny = sf::Color(50, 160, 70);
        }
        else if (typ == typPlanety::MARS)
        {
            // mars: czerwony, kratery ciemnoczerwone
            kolorCiala = sf::Color(200, 80, 50);
            ciemny = sf::Color(130, 40, 30);
        }
        else if (typ == typPlanety::JOWISZ)
        {
            // jowisz: beżowo-pomarańczowy, "kratery" to brązowe wiry (jak Wielka Czerwona Plama)
            kolorCiala = sf::Color(215, 175, 125);
            ciemny = sf::Color(170, 100, 65);
        }
        else
        {
            // każda kometa ma trochę inny odcień szarości
            int jasnosc = 140 + rand() % 60;
            kolorCiala = sf::Color(jasnosc, jasnosc - 10, jasnosc - 20);
            ciemny = sf::Color(jasnosc - 50, jasnosc - 55, jasnosc - 60);
        }
        ksztalt.setFillColor(kolorCiala);

        // 3-4 losowe kratery
        int ile = 3 + rand() % 2;
        for (int i = 0; i < ile; i++)
        {
            float kr = promien * (0.12f + (rand() % 9) / 100.f);               // wielkosc krateru
            float alfa = (rand() % 628) / 100.f;                               // losowy kierunek
            float odl = promien * (0.20f + 0.35f * (rand() % 100) / 100.f);    // odleglosc od srodka
            kratery.emplace_back(std::cos(alfa) * odl, std::sin(alfa) * odl, kr, ciemny);
        }
    }

    bool czyAktywna() const { return aktywna; } // czy kometa jest aktualnie na ekranie
    void dezaktywuj() { aktywna = false; }
    void odswiezKsztalt() { odswiez(); }
    typPlanety getTyp() const { return typ; }

    void odtworzZapis(typPlanety t, float r, float px, float py, float vx, float vy, float k, float obr)
    {
        typ = t;
        promien = r;
        ksztalt.setRadius(promien);
        x = px;
        y = py;
        predkoscX = vx;
        predkoscY = vy;
        kat = k;
        obrot = obr;
        aktywna = true;
        odswiez();
    }
    void resetuj(float mnoznikPredkosci = 1.0f)
    {
        aktywna = true;
        x = SZEROKOSC + 2 * promien;
        y = static_cast<float>(rand() % static_cast<int>(WYSOKOSC - 2 * promien));
        predkoscX = -static_cast<float>(3 + rand() % 4) * mnoznikPredkosci; // w lewo
        predkoscY = static_cast<float>(1 + rand() % 3) * mnoznikPredkosci;
        if (rand() % 2 == 0)
            predkoscY = -predkoscY;
        kat = (rand() % 628) / 100.f;
        obrot = ((rand() % 21) - 10) / 200.f; // -0.05 .. 0.05 rad na klatkę
        odswiez();
    }
    void przesun()
    {
        if (!aktywna)
            return;

        x += predkoscX;
        y += predkoscY;
        kat += obrot;

        // odbicia
        if (y <= 0.f)
        {
            y = 0.f;
            predkoscY = std::abs(predkoscY);
        }
        if (y >= WYSOKOSC - 2 * promien)
        {
            y = WYSOKOSC - 2 * promien;
            predkoscY = -std::abs(predkoscY);
        }

        // gdy wyleci za ekran
        if (x < -2 * promien || x > SZEROKOSC + 200.f)
            aktywna = false;

        odswiez();
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getPromien() const { return promien; }
    float srodekX() const { return x + promien; }
    float srodekY() const { return y + promien; }
    float getPredkoscX() const { return predkoscX; }
    float getPredkoscY() const { return predkoscY; }

    void ustawY(float noweY) { y = noweY; }
    void ustawPredkoscX(float vx) { predkoscX = vx; }
    void ustawPredkoscY(float vy) { predkoscY = vy; }

    void rysuj(sf::RenderWindow &okno)
    {
        if (!aktywna)
            return;
        okno.draw(ksztalt);
        for (auto &k : kratery)
            okno.draw(k.ksztalt);
    }

    sf::FloatRect granice() const
    {
        return ksztalt.getGlobalBounds();
    }
};