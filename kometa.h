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
    float kat, obrot; // aktualny kąt obrotu i prędkość obrotu (w radianach) (żeby te kratery byly randomowo)
    sf::CircleShape ksztalt;
    std::vector<krater> kratery;

    // ustawia kometę
    void odswiez()
    {
        ksztalt.setPosition({x, y});

        float cx = x + promien;
        float cy = y + promien;
        float c = std::cos(kat);
        float s = std::sin(kat);
        for (auto &k : kratery)// obraca kratery razem z kometa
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

    void resetuj()
    {
        aktywna = true;
        x = SZEROKOSC + 2 * promien;
        y = static_cast<float>(rand() % static_cast<int>(WYSOKOSC - 2 * promien));
        predkoscX = -static_cast<float>(3 + rand() % 4); // w lewo
        predkoscY = static_cast<float>(1 + rand() % 3);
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

    // zderzenie z drugą kometą: odbicie w pionie
    void zderzenie(kometa &inna)
    {
        if (!aktywna || !inna.aktywna)
            return;
        // komety niewidoczne (przed wejsciem do planszy) nie zderzają się
        if (x >= SZEROKOSC || inna.x >= SZEROKOSC)
            return;

        // różnica położeń środków kół (do robienia kolizji)
        float dx = (inna.x + inna.promien) - (x + promien);
        float dy = (inna.y + inna.promien) - (y + promien);
        float suma = promien + inna.promien;

        if (dx * dx + dy * dy >= suma * suma)
            return; // nie stykają się

        // zależnie od tego ktora kometa jest wyzej, ta idzie w gore, druga odbija ise w dol
        kometa &gorna = (dy >= 0.f) ? *this : inna;
        kometa &dolna = (dy >= 0.f) ? inna : *this;

        // ile trzeba je rozsunąć w pionie, żeby kółka ledwo się stykały
        float wymagany = std::sqrt(suma * suma - dx * dx);
        float brak = wymagany - std::abs(dy) + 0.5f;
        float gora = brak / 2.f;
        float dol = brak / 2.f;

        // jeśli jedna jest przy krawędzi ekranu, resztę przesuwa druga
        float miejsceGora = gorna.y;
        float miejsceDol = WYSOKOSC - 2 * dolna.promien - dolna.y;
        if (gora > miejsceGora) 
        { dol += gora - miejsceGora; gora = miejsceGora; }
        if (dol > miejsceDol) 
        { gora += dol - miejsceDol; dol = miejsceDol; }

        gorna.y = std::max(0.f, gorna.y - gora);
        dolna.y = std::min(WYSOKOSC - 2 * dolna.promien, dolna.y + dol);

        // prędkość pozioma: obie lecą tak samo (średnia), więc ta z tyłu nie dogoni tej z przodu
        float sredniaX = (predkoscX + inna.predkoscX) / 2.f;
        predkoscX = sredniaX;
        inna.predkoscX = sredniaX;

        // odbicie w pionie liczymy RAZ: tylko jeśli jeszcze się nie oddalają
        if (gorna.predkoscY >= dolna.predkoscY)
        {
            const float SPREZYSTOSC = 1.0f; // 1.0 = Vy = -Vy, 0.8 = traci 20% prędkości
            float vGorna = std::abs(gorna.predkoscY) * SPREZYSTOSC;
            float vDolna = std::abs(dolna.predkoscY) * SPREZYSTOSC;
            if (vGorna < 1.f) vGorna = 1.f; // żeby nie zawisły w miejscu
            if (vDolna < 1.f) vDolna = 1.f;

            gorna.predkoscY = -vGorna; // wyższa leci w górę
            dolna.predkoscY = vDolna;  // niższa leci w dół
        }

        odswiez();
        inna.odswiez();
    }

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