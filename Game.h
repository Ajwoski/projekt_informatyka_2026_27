#pragma once
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
#include <optional>
#include <vector>
#include <cmath>
#include <algorithm>
#include "stale.h"
#include "statek.h"
#include "kometa.h"
#include "menu.h"
#include "strzal.h"
#include "zderzenia.h"

const int ILOSC_KOMET = 8;
const float COOLDOWN_STRZALU = 5.f;
const char *const PLIK_ZAPISU = "zapis_gry.txt";

class Game
{
private:
    enum class Stan { MENU, USTAWIENIA, POMOC, GRA, PAUZA };
    Stan stanPoprzedni = Stan::MENU;

    ustawienia ust;
    sf::Text napis;
    Stan stan;
    statek *gracz = nullptr;
    strzal pocisk;

    sf::Clock zegarStrzal;


    sf::RectangleShape ikonaStrzalu;
    sf::ConvexShape zycieIkona;
    std::vector<kometa> komety;
    sf::Clock zegar;
    sf::Clock zegarKoniec;
    float czasDoNastepnejFali;
    bool strzalGotowy;
    bool koniecGry;
public:
    Game()
        : napis(ust.czcionka, U"Rozbiłeś się!\nGra zakończona", 48),
          koniecGry(false),
          stan(Stan::MENU),
          strzalGotowy(false),
          ikonaStrzalu({28.f, 10.f}),
          zycieIkona(60),
          czasDoNastepnejFali(1.f)
    {
        napis.setFillColor(sf::Color::Red);

        sf::FloatRect ramka = napis.getLocalBounds();
        napis.setOrigin({ramka.position.x + ramka.size.x / 2.f,
                         ramka.position.y + ramka.size.y / 2.f});
        napis.setPosition({SZEROKOSC / 2.f, WYSOKOSC / 2.f});

        ikonaStrzalu.setPosition({static_cast<float>(SZEROKOSC) - 48.f, 20.f});
        ikonaStrzalu.setOutlineThickness(2.f);
        ikonaStrzalu.setOutlineColor(sf::Color::White);

        srand(static_cast<unsigned>(time(nullptr)));

        zycieIkona.setFillColor(sf::Color(230, 50, 60));
        for (int i = 0; i < 60; ++i) {
            float t = i * 2.f * 3.14159f / 60.f;
            float x = 16.f * std::pow(std::sin(t), 3.f);
            float y = -(13.f * std::cos(t) - 5.f * std::cos(2.f * t) - 2.f * std::cos(3.f * t) - std::cos(4.f * t));
            zycieIkona.setPoint(i, {10.f + x * 0.6f, 10.f + y * 0.6f});
        }

        for (int i = 0; i < ILOSC_KOMET; i++)
        {
            typPlanety typ = static_cast<typPlanety>(rand() % 4);
            komety.emplace_back(15.f + rand() % 26, typ);
        }
    }

    ~Game()
    {
        delete gracz;
        gracz = nullptr;
    }

    void run()
    {
        while (ust.okno.isOpen())
        {
            zdarzenia();
            aktualizuj();
            rysuj();
        }
    }

private:
    bool zapiszStanGry(const std::string &sciezka = PLIK_ZAPISU) const
    {
        std::ofstream plik(sciezka, std::ios::trunc);
        if (!plik.is_open())
            return false;

        int aktywne = 0;
        for (const auto &k : komety)
            if (k.czyAktywna())
                aktywne++;

        plik << "trudnosc=" << trudnosc_tekst(ust.cfg.trudnosc) << "\n";
        plik << "zycia=" << (gracz != nullptr ? gracz->ileZyc() : 0) << "\n";
        plik << "gracz_y=" << (gracz != nullptr ? gracz->getY() : WYSOKOSC / 2.f) << "\n";
        plik << "strzal_gotowy=" << (strzalGotowy ? 1 : 0) << "\n";
        plik << "czas_do_fali=" << czasDoNastepnejFali << "\n";
        plik << "aktywne_komety=" << aktywne << "\n";

        for (const auto &k : komety)
        {
            if (!k.czyAktywna())
                continue;
            plik << "kometa="
                 << static_cast<int>(k.getTyp()) << " "
                 << k.getPromien() << " "
                 << k.getX() << " "
                 << k.getY() << " "
                 << k.getPredkoscX() << " "
                 << k.getPredkoscY() << "\n";
        }

        return plik.good();
    }

    bool wczytajStanGry(const std::string &sciezka = PLIK_ZAPISU)
    {
        std::ifstream plik(sciezka);
        if (!plik.is_open())
            return false;

        int zyciaWczytane = ust.cfg.liczbaZyc();
        float graczYWczytane = WYSOKOSC / 2.f;
        bool gotowyWczytane = false;
        float falaWczytane = 1.f;
        std::vector<kometa> noweKomety;
        noweKomety.reserve(ILOSC_KOMET);

        std::string linia;
        while (std::getline(plik, linia))
        {
            if (!linia.empty() && linia.back() == '\r')
                linia.pop_back();

            auto eq = linia.find('=');
            if (eq == std::string::npos)
                continue;

            std::string klucz = linia.substr(0, eq);
            std::string wartosc = linia.substr(eq + 1);

            if (klucz == "trudnosc")
                ust.cfg.trudnosc = tekst_trudnosc(wartosc);
            else if (klucz == "zycia")
                zyciaWczytane = std::max(0, std::stoi(wartosc));
            else if (klucz == "gracz_y")
                graczYWczytane = std::stof(wartosc);
            else if (klucz == "strzal_gotowy")
                gotowyWczytane = (wartosc == "1");
            else if (klucz == "czas_do_fali")
                falaWczytane = std::max(0.1f, std::stof(wartosc));
            else if (klucz == "kometa" && static_cast<int>(noweKomety.size()) < ILOSC_KOMET)
            {
                std::istringstream iss(wartosc);
                int typInt = 0;
                float r = 20.f, px = SZEROKOSC, py = 100.f, vx = -3.f, vy = 1.f;
                if (iss >> typInt >> r >> px >> py >> vx >> vy)
                {
                    kometa k(r, static_cast<typPlanety>(std::clamp(typInt, 0, 3)));
                    k.odtworzZapis(static_cast<typPlanety>(std::clamp(typInt, 0, 3)), r, px, py, vx, vy, 0.f, 0.f);
                    noweKomety.push_back(std::move(k));
                }
            }
        }

        while (static_cast<int>(noweKomety.size()) < ILOSC_KOMET)
        {
            typPlanety typ = static_cast<typPlanety>(rand() % 4);
            noweKomety.emplace_back(15.f + rand() % 26, typ);
        }

        komety = std::move(noweKomety);

        delete gracz;
        gracz = new statek(40.f, 100.f, graczYWczytane, zyciaWczytane);
        pocisk.dezaktywuj();
        strzalGotowy = gotowyWczytane;
        zegarStrzal.restart();
        czasDoNastepnejFali = falaWczytane;
        zegar.restart();
        koniecGry = false;
        ust.ustawStatusPauzy(U"");
        stan = Stan::GRA;
        return true;
    }

    void wyjdzDoMenu()
    {
        koniecGry = false;
        pocisk.dezaktywuj();
        delete gracz;
        gracz = nullptr;
        for (auto &k : komety)
            k.dezaktywuj();
        ust.ustawStatusPauzy(U"");
        stan = Stan::MENU;
    }

    void rozpocznijNowaGre()
    {
        delete gracz;
        gracz = new statek(40.f, 100.f, WYSOKOSC / 2.f, ust.cfg.liczbaZyc());
        pocisk.dezaktywuj();
        zegarStrzal.restart();
        strzalGotowy = false;
        koniecGry = false;
        ust.ustawStatusPauzy(U"");
        stan = Stan::GRA;
        zegar.restart();
        czasDoNastepnejFali = 1.f;
    }

    void zdarzenia()
    {
        while (const std::optional zdarzenie = ust.okno.pollEvent())
        {
            if (zdarzenie->is<sf::Event::Closed>())
                ust.okno.close();

            if (zdarzenie->is<sf::Event::Resized>())
                ust.zastosujWidok();

            if (stan == Stan::MENU)
            {
                if (const auto *mysz = zdarzenie->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mysz->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f punkt = ust.okno.mapPixelToCoords(mysz->position);
                        wyborMenu wybor = ust.klikniecie(punkt);

                        if (wybor == wyborMenu::ROZPOCZNIJ_GRE)
                        {
                            rozpocznijNowaGre();
                        }
                        else if (wybor == wyborMenu::WCZYTAJ_GRE)
                        {
                            wczytajStanGry();
                        }
                        else if (wybor == wyborMenu::USTAWIENIA)
                        {
                            stan = Stan::USTAWIENIA;
                        }
                        else if (wybor == wyborMenu::POMOC)
                        {
                            stanPoprzedni = Stan::MENU;
                            stan = Stan::POMOC;
                        }
                        else if (wybor == wyborMenu::WYJDZ)
                        {
                            ust.okno.close();
                        }
                    }
                }
            }
            else if (stan == Stan::USTAWIENIA)
            {
                if (const auto *mysz = zdarzenie->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mysz->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f punkt = ust.okno.mapPixelToCoords(mysz->position);
                        wyborUstawien akcja = ust.klikniecieUstawien(punkt);

                        if (akcja == wyborUstawien::ZAPISZ_I_WROC)
                        {
                            stan = Stan::MENU;
                        }
                    }
                }
            }
            else if (stan == Stan::POMOC)
            {
                if (const auto *mysz = zdarzenie->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mysz->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f punkt = ust.okno.mapPixelToCoords(mysz->position);
                        if (ust.kliknieciePomocy(punkt))
                            stan = stanPoprzedni;
                    }
                }
            }
            else if (stan == Stan::GRA && !koniecGry)
            {
                if (const auto *klawisz = zdarzenie->getIf<sf::Event::KeyPressed>())
                {
                    if (klawisz->code == sf::Keyboard::Key::Escape)
                    {
                        ust.ustawStatusPauzy(U"");
                        stan = Stan::PAUZA;
                    }
                    else if (klawisz->code == sf::Keyboard::Key::Space && strzalGotowy && !pocisk.czyAktywny() && gracz != nullptr)
                    {
                        sf::Vector2f start = gracz->punktWystrzalu();
                        pocisk.wystrzel(start.x, start.y, PREDKOSC_STRZALU);
                        strzalGotowy = false;
                        zegarStrzal.restart();
                    }
                }
            }
            else if (stan == Stan::PAUZA)
            {
                if (const auto *klawisz = zdarzenie->getIf<sf::Event::KeyPressed>())
                {
                    if (klawisz->code == sf::Keyboard::Key::Escape)
                    {
                        ust.ustawStatusPauzy(U"");
                        stan = Stan::GRA;
                    }
                }
                else if (const auto *mysz = zdarzenie->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mysz->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f punkt = ust.okno.mapPixelToCoords(mysz->position);
                        wyborPauzy akcja = ust.kliknieciePauzy(punkt);

                        if (akcja == wyborPauzy::WROC)
                        {
                            ust.ustawStatusPauzy(U"");
                            stan = Stan::GRA;
                        }
                        else if (akcja == wyborPauzy::ZAPISZ)
                        {
                            if (zapiszStanGry())
                                ust.ustawStatusPauzy(U"Zapisano do zapis_gry.txt");
                            else
                                ust.ustawStatusPauzy(U"Błąd zapisu pliku!");
                        }
                        else if (akcja == wyborPauzy::WYJDZ_DO_MENU)
                        {
                            wyjdzDoMenu();
                        }
                    }
                }
            }
        }
    }

    void aktualizuj()
    {
        if (stan == Stan::MENU)
            ust.podswietlPrzyciski();
        else if (stan == Stan::USTAWIENIA)
            ust.podswietlPrzyciskiUstawien();
        else if (stan == Stan::POMOC)
            ust.podswietlPrzyciskiPomocy();
        else if (stan == Stan::PAUZA)
            ust.podswietlPrzyciskiPauzy();

        if (stan == Stan::MENU || stan == Stan::USTAWIENIA || stan == Stan::POMOC || (stan == Stan::GRA && !koniecGry))
            ust.przesunTlo();

        if (stan == Stan::GRA && !koniecGry)
        {
            if (!strzalGotowy && zegarStrzal.getElapsedTime().asSeconds() >= COOLDOWN_STRZALU)
            {
                strzalGotowy = true;
            }

            ikonaStrzalu.setFillColor(strzalGotowy ? sf::Color(80, 230, 255) : sf::Color(55, 65, 85));

            if (gracz != nullptr)
                gracz->przesun();
            pocisk.przesun();

            if (zegar.getElapsedTime().asSeconds() >= czasDoNastepnejFali)
            {
                int ile = 2 + rand() % 3;
                for (auto &k : komety)
                {
                    if (ile == 0)
                        break;
                    if (!k.czyAktywna())
                    {
                        k.resetuj(ust.cfg.mnoznik_V_komet());
                        ile--;
                    }
                }
                zegar.restart();
                czasDoNastepnejFali = (1.5f + (rand() % 20) / 10.f) * ust.cfg.mnoznikOdstepuFal();
            }

            for (auto &k : komety)
            {
                if (!k.czyAktywna())
                    continue;

                k.przesun();
                zderzenia::kolizjaStrzalKometa(pocisk, k);
                if (gracz != nullptr)
                    zderzenia::kolizjaStatekKometa(*gracz, k, koniecGry, zegarKoniec);
            }

            for (size_t i = 0; i < komety.size(); i++)
                for (size_t j = i + 1; j < komety.size(); j++)
                    zderzenia::kolizjaKomet(komety[i], komety[j]);
        }

        if (koniecGry && zegarKoniec.getElapsedTime().asSeconds() >= 2.f)
        {
            wyjdzDoMenu();
        }
    }

    void rysuj()
    {
        ust.okno.clear(sf::Color::Black);
        ust.rysujTlo();

        if (stan == Stan::MENU)
        {
            ust.rysujMenu();
        }
        else if (stan == Stan::USTAWIENIA)
        {
            ust.rysujUstawienia();
        }
        else if (stan == Stan::POMOC)
        {
            ust.rysujPomoc();
        }
        else
        {
            if (gracz != nullptr)
                gracz->rysuj(ust.okno);
            pocisk.rysuj(ust.okno);
            for (auto &k : komety)
                k.rysuj(ust.okno);

            if (gracz != nullptr)
            {
                for (int i = 0; i < gracz->ileZyc(); i++)
                {
                    zycieIkona.setPosition({15.f + i * 28.f, 15.f});
                    ust.okno.draw(zycieIkona);
                }
            }

            ust.okno.draw(ikonaStrzalu);

            if (stan == Stan::PAUZA)
                ust.rysujPauzy();

            if (koniecGry)
                ust.okno.draw(napis);
        }

        ust.okno.display();
    }
};