#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <optional>
#include <vector>
#include <cmath>
#include <algorithm>
#include "stale.h"
#include "statek.h"
#include "kometa.h"
#include "przycisk.h"

const int ILOSC_KOMET = 8;

int main()
{
    // czcionka do tekstu w programie
    sf::Font czcionka;
    if (!czcionka.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        std::cout << "Nie znaleziono czcionki!\n";
        return 1;
    }

    sf::Text napis(czcionka, U"Rozbiłeś się!\nGra zakończona", 48);
    napis.setFillColor(sf::Color::Red);

    // wyśrodkowanie na ekranie
    sf::FloatRect ramka = napis.getLocalBounds();
    napis.setOrigin({ramka.position.x + ramka.size.x / 2.f,
                     ramka.position.y + ramka.size.y / 2.f});
    napis.setPosition({SZEROKOSC / 2.f, WYSOKOSC / 2.f});

    bool koniecGry = false;

    srand(static_cast<unsigned>(time(nullptr))); // losowe prędkości i pozycje komet

    sf::RenderWindow okno(sf::VideoMode({SZEROKOSC, WYSOKOSC}), "Gra statek ;)"); // tworzenie okna
    okno.setFramerateLimit(60);

    // tło: plik tlo.png musi leżeć w folderze projektu (obok GRA.cpp)
    sf::Texture tloTekstura;
    if (!tloTekstura.loadFromFile("tlo.png"))
    {
        std::cout << "Nie znaleziono pliku tlo.png!\n";
        return 1;
    }
    tloTekstura.setRepeated(true); 
    sf::Sprite tlo(tloTekstura);
    tlo.setColor(sf::Color(170, 170, 170));
    int tloY = std::max(0, (static_cast<int>(tloTekstura.getSize().y) - WYSOKOSC) / 2); 
    float przesuniecieTla = 0.f;

    statek gracz(40.f, 100.f, WYSOKOSC / 2.f);

    // ikona życia w rogu
    sf::ConvexShape zycieIkona(60);
    zycieIkona.setFillColor(sf::Color(230, 50, 60));
    for (int i = 0; i < 60; ++i) {
        float t = i * 2.f * 3.14159f / 60.f;
        float x = 16.f * std::pow(std::sin(t), 3.f);
        float y = -(13.f * std::cos(t) - 5.f * std::cos(2.f * t) - 2.f * std::cos(3.f * t) - std::cos(4.f * t));
        zycieIkona.setPoint(i, {10.f + x * 0.6f, 10.f + y * 0.6f});
    }
    std::vector<kometa> komety;
        for (int i = 0; i < ILOSC_KOMET; i++)
    {
        // losowy rodzaj: kometa, ziemia, mars albo jowisz
        typPlanety typ = static_cast<typPlanety>(rand() % 4);
        komety.emplace_back(15.f + rand() % 26, typ); // promień 15..40, każda inna
    }

    sf::Clock zegar;
    float czasDoNastepnejFali = 1.f; // pierwsza fala po 1 sekundzie
    sf::Clock zegarKoniec; // odlicza czas od przegranej


    // MENU
    enum class Stan { MENU, GRA };
    Stan stan = Stan::MENU;

    sf::Text tytul(czcionka, U"Gra statek", 64);
    tytul.setFillColor(sf::Color::White);
    wysrodkuj(tytul, SZEROKOSC / 2.f, 140.f);

    przycisk przyciskGraj(czcionka, U"Graj", SZEROKOSC / 2.f, 300.f, 240.f, 60.f);
    przycisk przyciskWyjdz(czcionka, U"Wyjdź", SZEROKOSC / 2.f, 390.f, 240.f, 60.f);

    while (okno.isOpen())
    {
        while (const std::optional zdarzenie = okno.pollEvent())
        {
            if (zdarzenie->is<sf::Event::Closed>())
                okno.close();

            // kliknięcia w menu
            if (stan == Stan::MENU)
            {
                if (const auto *mysz = zdarzenie->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mysz->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f punkt = okno.mapPixelToCoords(mysz->position);

                        if (przyciskGraj.czyNad(punkt))
                        {
                            stan = Stan::GRA;
                            zegar.restart(); // pierwsza fala komet dopiero po rozpoczęciu gry
                            czasDoNastepnejFali = 1.f;
                        }
                        else if (przyciskWyjdz.czyNad(punkt))
                        {
                            okno.close();
                        }
                    }
                }
            }
        }

        // podświetlanie przycisków pod myszą
        if (stan == Stan::MENU) 
        {
            sf::Vector2f punkt = okno.mapPixelToCoords(sf::Mouse::getPosition(okno));
            przyciskGraj.ustawNajechany(przyciskGraj.czyNad(punkt));
            przyciskWyjdz.ustawNajechany(przyciskWyjdz.czyNad(punkt));
        }

        // tło przesuwa się w lewo
        if (stan == Stan::MENU || !koniecGry)
        {
            przesuniecieTla += 0.6f;
            if (przesuniecieTla >= static_cast<float>(tloTekstura.getSize().x))
                przesuniecieTla -= static_cast<float>(tloTekstura.getSize().x);
        }

        // sterowanie i ruchy (tylko w trakcie gry)
        if (stan == Stan::GRA && !koniecGry)
        {
            gracz.przesun();

            // co jakiś czas wypuści 2-4 komety
            if (zegar.getElapsedTime().asSeconds() >= czasDoNastepnejFali)
            {
                int ile = 2 + rand() % 2;
                for (auto &k : komety)
                {
                    if (ile == 0)
                        break;
                    if (!k.czyAktywna())
                    {
                        k.resetuj();
                        ile--;
                    }
                }
                zegar.restart();
                czasDoNastepnejFali = 1.5f + (rand() % 20) / 10.f;
            }

            for (auto &k : komety)
            {
                if (!k.czyAktywna())
                    continue;

                k.przesun();

                // trafienie (przenikanie przez statek)
                if (!gracz.nietykalny() && gracz.granice().findIntersection(k.granice()))
                {
                    k.dezaktywuj(); // kometa, która trafiła, znika
                    if (gracz.trafiony())
                    {
                        koniecGry = true;
                        zegarKoniec.restart(); //odliczanie do powrotu do menu
                    }
                }
            }

            // kolizje komet 
            for (size_t i = 0; i < komety.size(); i++)
                for (size_t j = i + 1; j < komety.size(); j++)
                    komety[i].zderzenie(komety[j]);
        }

        // po przegranej powrot do menu
        if (koniecGry && zegarKoniec.getElapsedTime().asSeconds() >= 2.f)
        {
            koniecGry = false;
            stan = Stan::MENU;
            gracz = statek(40.f, 100.f, WYSOKOSC / 2.f); // stan poprzedni jakby ktos chcial zagrac ponownie
            for (auto &k : komety)
                k.dezaktywuj(); // wszystkie komety znikają z planszy
        }

        //rysowanie 
        tlo.setTextureRect(sf::IntRect({static_cast<int>(przesuniecieTla), tloY}, {SZEROKOSC, WYSOKOSC}));

        okno.clear(sf::Color::Black);
        okno.draw(tlo);

        if (stan == Stan::MENU)
        {
            okno.draw(tytul);
            przyciskGraj.rysuj(okno);
            przyciskWyjdz.rysuj(okno);
        }
        else
        {
            gracz.rysuj(okno);
            for (auto &k : komety)
                k.rysuj(okno);

            // pozostałe życia
            for (int i = 0; i < gracz.ileZyc(); i++)
            {
                zycieIkona.setPosition({15.f + i * 28.f, 15.f});
                okno.draw(zycieIkona);
            }

            if (koniecGry)
                okno.draw(napis);
        }

        okno.display();
    }
}