#pragma once
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include "stale.h"
#include "przycisk.h"

// co kliknięto w menu głównym
enum class wyborMenu { BRAK, ROZPOCZNIJ_GRE, WCZYTAJ_GRE, USTAWIENIA, POMOC, WYJDZ };

// co kliknięto w oknie ustawień
enum class wyborUstawien { BRAK, ZMIEN_TRUDNOSC, ZMIEN_ROZDZIELCZOSC, ZMIEN_SKALOWANIE, ZAPISZ_I_WROC };

// co kliknięto w oknie pauzy
enum class wyborPauzy { BRAK, WROC, ZAPISZ, WYJDZ_DO_MENU };

struct zasoby
{
    sf::Font czcionka;
    sf::Texture tloTekstura;

    zasoby()
    {
        if (!czcionka.openFromFile("C:/Windows/Fonts/arial.ttf"))
        {
            std::cout << "Nie znaleziono czcionki!\n";
            std::exit(1);
        }

        if (!tloTekstura.loadFromFile("tlo.png"))
        {
            std::cout << "Nie znaleziono pliku tlo.png!\n";
            std::exit(1);
        }
        tloTekstura.setRepeated(true);
    }
};

// okno gry, tło, menu główne, ekran ustawień, pomoc oraz pauza
class ustawienia : public zasoby
{
public: //private jest później
    Konfiguracja cfg;
    sf::RenderWindow okno;
    przycisk przyciskGraj;
    przycisk przyciskWczytaj;
    przycisk przyciskUstawienia;
    przycisk przyciskPomoc;
    przycisk przyciskWyjdz;

    ustawienia()//inicjalizacja wykonywana w kolejności deklaracji pól klasy
        : cfg(wczytajUstawienia()),
          okno(sf::VideoMode({cfg.szerokoscOkna(), cfg.wysokoscOkna()}), "Gra statek ;)"),

          przyciskGraj(czcionka, U"Graj", SZEROKOSC / 2.f, 225.f, 240.f, 52.f),
          przyciskWczytaj(czcionka, U"Wczytaj zapis", SZEROKOSC / 2.f, 287.f, 240.f, 52.f),
          przyciskUstawienia(czcionka, U"Ustawienia", SZEROKOSC / 2.f, 349.f, 240.f, 52.f),
          przyciskPomoc(czcionka, U"Pomoc", SZEROKOSC / 2.f, 411.f, 240.f, 52.f),
          przyciskWyjdz(czcionka, U"Wyjdź", SZEROKOSC / 2.f, 473.f, 240.f, 52.f),

          tlo(tloTekstura),
          przesuniecieTla(0.f),
          tloY(std::max(0, (static_cast<int>(tloTekstura.getSize().y) - WYSOKOSC) / 2)),
          tytul(czcionka, U"Gra statek", 64),

          panelPomocy({580.f, 460.f}),
          tytulPomocy(czcionka, U"Pomoc", 46),
          tekstPomocy(czcionka,
                      U"Sterowanie:\n"
                      U"• W / S lub Strzałki góra / dół – ruch statku\n"
                      U"• Spacja – strzał \n(odnawia się co 5 s, sygnalizuje ikonka)\n"
                      U"• ESC – pauza w trakcie gry\n\n"
                      U"Zasady:\n"
                      U"• Unikaj komet i planet lub zestrzel je strzałem\n"
                      U"• Zderzenia z kometami odbierają życia",
                      24),
          przyciskWrocPomoc(czcionka, U"Wróć", SZEROKOSC / 2.f, 470.f, 240.f, 56.f),

          panelUstawien({540.f, 460.f}),
          tytulUstawien(czcionka, U"Ustawienia", 46),

          przyciskTrudnosc(czcionka, etykietaTrudnosci(), SZEROKOSC / 2.f, 220.f, 440.f, 56.f),
          przyciskRozdzielczosc(czcionka, etykietaRozdzielczosci(), SZEROKOSC / 2.f, 295.f, 440.f, 56.f),
          przyciskSkalowanie(czcionka, etykietaSkalowania(), SZEROKOSC / 2.f, 370.f, 440.f, 56.f),
          przyciskZapisz(czcionka, U"Zapisz i wróć", SZEROKOSC / 2.f, 465.f, 280.f, 58.f),

          panelPauzy({460.f, 420.f}),
          tytulPauzy(czcionka, U"Pauza", 48),
          statusPauzy(czcionka, U"", 22),
          przyciskWrocPauza(czcionka, U"Wróć", SZEROKOSC / 2.f, 245.f, 260.f, 56.f),
          przyciskZapiszPauza(czcionka, U"Zapisz", SZEROKOSC / 2.f, 320.f, 260.f, 56.f),
          przyciskWyjdzPauza(czcionka, U"Wyjdź", SZEROKOSC / 2.f, 395.f, 260.f, 56.f)
    {
        okno.setFramerateLimit(60);
        tlo.setColor(sf::Color(170, 170, 170));

        tytul.setFillColor(sf::Color::White);
        wysrodkuj(tytul, SZEROKOSC / 2.f, 140.f);

        panelPomocy.setOrigin({290.f, 230.f});
        panelPomocy.setPosition({SZEROKOSC / 2.f, WYSOKOSC / 2.f + 10.f});
        panelPomocy.setFillColor(sf::Color(15, 22, 42, 225));
        panelPomocy.setOutlineThickness(2.f);
        panelPomocy.setOutlineColor(sf::Color(150, 180, 255));

        tytulPomocy.setFillColor(sf::Color::White);
        wysrodkuj(tytulPomocy, SZEROKOSC / 2.f, 125.f);

        tekstPomocy.setFillColor(sf::Color(230, 238, 255));
        tekstPomocy.setPosition({SZEROKOSC / 2.f - 255.f, 170.f});

        panelUstawien.setOrigin({270.f, 230.f});
        panelUstawien.setPosition({SZEROKOSC / 2.f, WYSOKOSC / 2.f + 10.f});
        panelUstawien.setFillColor(sf::Color(15, 22, 42, 225));
        panelUstawien.setOutlineThickness(2.f);
        panelUstawien.setOutlineColor(sf::Color(150, 180, 255));

        tytulUstawien.setFillColor(sf::Color::White);
        wysrodkuj(tytulUstawien, SZEROKOSC / 2.f, 130.f);

        panelPauzy.setOrigin({230.f, 210.f});
        panelPauzy.setPosition({SZEROKOSC / 2.f, WYSOKOSC / 2.f});
        panelPauzy.setFillColor(sf::Color(15, 22, 42, 230));
        panelPauzy.setOutlineThickness(2.f);
        panelPauzy.setOutlineColor(sf::Color(150, 180, 255));

        tytulPauzy.setFillColor(sf::Color::White);
        wysrodkuj(tytulPauzy, SZEROKOSC / 2.f, 150.f);

        statusPauzy.setFillColor(sf::Color(120, 240, 160));
        wysrodkuj(statusPauzy, SZEROKOSC / 2.f, 455.f);

        zastosujWidok();
    }

    void ustawStatusPauzy(const sf::String &tekst)
    {
        statusPauzy.setString(tekst);
        wysrodkuj(statusPauzy, SZEROKOSC / 2.f, 455.f);
    }

    void zastosujWidok()
    {
        sf::View widok(sf::FloatRect({0.f, 0.f}, {static_cast<float>(SZEROKOSC), static_cast<float>(WYSOKOSC)}));

        if (cfg.skalowanie == Tryb_Skalowania::DOPASOWANE)
        {
            float proporcjeOkna = static_cast<float>(okno.getSize().x) / static_cast<float>(okno.getSize().y);
            float proporcjeGry = static_cast<float>(SZEROKOSC) / static_cast<float>(WYSOKOSC);

            if (proporcjeOkna > proporcjeGry)
            {
                float szerokoscWidoku = proporcjeGry / proporcjeOkna;
                widok.setViewport(sf::FloatRect({(1.f - szerokoscWidoku) / 2.f, 0.f}, {szerokoscWidoku, 1.f}));
            }
            else if (proporcjeOkna < proporcjeGry)
            {
                float wysokoscWidoku = proporcjeOkna / proporcjeGry;
                widok.setViewport(sf::FloatRect({0.f, (1.f - wysokoscWidoku) / 2.f}, {1.f, wysokoscWidoku}));
            }
        }
        else
        {
            widok.setViewport(sf::FloatRect({0.f, 0.f}, {1.f, 1.f}));
        }

        okno.setView(widok);
    }

    void przesunTlo()
    {
        przesuniecieTla += 0.6f;
        if (przesuniecieTla >= static_cast<float>(tloTekstura.getSize().x))
            przesuniecieTla -= static_cast<float>(tloTekstura.getSize().x);
    }

    void rysujTlo()
    {
        tlo.setTextureRect(sf::IntRect({static_cast<int>(przesuniecieTla), tloY}, {SZEROKOSC, WYSOKOSC}));
        okno.draw(tlo);
    }

    bool czyIstniejeZapis(const std::string &sciezka = "zapis_gry.txt") const
    {
        std::ifstream plik(sciezka);
        return plik.good();
    }

    void podswietlPrzyciski()
    {
        sf::Vector2f punkt = okno.mapPixelToCoords(sf::Mouse::getPosition(okno));
        przyciskGraj.ustawNajechany(przyciskGraj.czyNad(punkt));
        if (czyIstniejeZapis())
            przyciskWczytaj.ustawNajechany(przyciskWczytaj.czyNad(punkt));
        przyciskUstawienia.ustawNajechany(przyciskUstawienia.czyNad(punkt));
        przyciskPomoc.ustawNajechany(przyciskPomoc.czyNad(punkt));
        przyciskWyjdz.ustawNajechany(przyciskWyjdz.czyNad(punkt));
    }

    void podswietlPrzyciskiPomocy()
    {
        sf::Vector2f punkt = okno.mapPixelToCoords(sf::Mouse::getPosition(okno));
        przyciskWrocPomoc.ustawNajechany(przyciskWrocPomoc.czyNad(punkt));
    }

    void podswietlPrzyciskiUstawien()
    {
        sf::Vector2f punkt = okno.mapPixelToCoords(sf::Mouse::getPosition(okno));
        przyciskTrudnosc.ustawNajechany(przyciskTrudnosc.czyNad(punkt));
        przyciskRozdzielczosc.ustawNajechany(przyciskRozdzielczosc.czyNad(punkt));
        przyciskSkalowanie.ustawNajechany(przyciskSkalowanie.czyNad(punkt));
        przyciskZapisz.ustawNajechany(przyciskZapisz.czyNad(punkt));
    }

    void podswietlPrzyciskiPauzy()
    {
        sf::Vector2f punkt = okno.mapPixelToCoords(sf::Mouse::getPosition(okno));
        przyciskWrocPauza.ustawNajechany(przyciskWrocPauza.czyNad(punkt));
        przyciskZapiszPauza.ustawNajechany(przyciskZapiszPauza.czyNad(punkt));
        przyciskWyjdzPauza.ustawNajechany(przyciskWyjdzPauza.czyNad(punkt));
    }

    wyborMenu klikniecie(sf::Vector2f punkt) const
    {
        if (przyciskGraj.czyNad(punkt))
            return wyborMenu::ROZPOCZNIJ_GRE;
        if (czyIstniejeZapis() && przyciskWczytaj.czyNad(punkt))
            return wyborMenu::WCZYTAJ_GRE;
        if (przyciskUstawienia.czyNad(punkt))
            return wyborMenu::USTAWIENIA;
        if (przyciskPomoc.czyNad(punkt))
            return wyborMenu::POMOC;
        if (przyciskWyjdz.czyNad(punkt))
            return wyborMenu::WYJDZ;
        return wyborMenu::BRAK;
    }

    bool kliknieciePomocy(sf::Vector2f punkt) const
    {
        return przyciskWrocPomoc.czyNad(punkt);
    }

    wyborUstawien klikniecieUstawien(sf::Vector2f punkt)
    {
        if (przyciskTrudnosc.czyNad(punkt))
        {
            if (cfg.trudnosc == Trudnosc::Latwy)       cfg.trudnosc = Trudnosc::Sredni;
            else if (cfg.trudnosc == Trudnosc::Sredni) cfg.trudnosc = Trudnosc::Trudny;
            else                                       cfg.trudnosc = Trudnosc::Latwy;

            odswiezPrzyciskiUstawien();
            return wyborUstawien::ZMIEN_TRUDNOSC;
        }
        if (przyciskRozdzielczosc.czyNad(punkt))
        {
            if (cfg.rozdzielczosc == Rozdzielczosci::R_800x600)        cfg.rozdzielczosc = Rozdzielczosci::R_1280x720;
            else if (cfg.rozdzielczosc == Rozdzielczosci::R_1280x720)  cfg.rozdzielczosc = Rozdzielczosci::R_1920x1080;
            else                                                       cfg.rozdzielczosc = Rozdzielczosci::R_800x600;

            zmienRozmiarOkna();
            odswiezPrzyciskiUstawien();
            return wyborUstawien::ZMIEN_ROZDZIELCZOSC;
        }
        if (przyciskSkalowanie.czyNad(punkt))
        {
            cfg.skalowanie = (cfg.skalowanie == Tryb_Skalowania::DOPASOWANE)
                                 ? Tryb_Skalowania::ROZCIAGNIETE
                                 : Tryb_Skalowania::DOPASOWANE;
            zastosujWidok();
            odswiezPrzyciskiUstawien();
            return wyborUstawien::ZMIEN_SKALOWANIE;
        }
        if (przyciskZapisz.czyNad(punkt))
        {
            zapiszUstawienia(cfg);
            return wyborUstawien::ZAPISZ_I_WROC;
        }
        return wyborUstawien::BRAK;
    }

    wyborPauzy kliknieciePauzy(sf::Vector2f punkt) const
    {
        if (przyciskWrocPauza.czyNad(punkt))
            return wyborPauzy::WROC;
        if (przyciskZapiszPauza.czyNad(punkt))
            return wyborPauzy::ZAPISZ;
        if (przyciskWyjdzPauza.czyNad(punkt))
            return wyborPauzy::WYJDZ_DO_MENU;
        return wyborPauzy::BRAK;
    }

    void rysujMenu()
    {
        okno.draw(tytul);
        przyciskGraj.rysuj(okno);
        if (czyIstniejeZapis())
            przyciskWczytaj.rysuj(okno);
        przyciskUstawienia.rysuj(okno);
        przyciskPomoc.rysuj(okno);
        przyciskWyjdz.rysuj(okno);
    }

    void rysujPomoc()
    {
        okno.draw(panelPomocy);
        okno.draw(tytulPomocy);
        okno.draw(tekstPomocy);
        przyciskWrocPomoc.rysuj(okno);
    }

    void rysujUstawienia()
    {
        okno.draw(panelUstawien);
        okno.draw(tytulUstawien);
        przyciskTrudnosc.rysuj(okno);
        przyciskRozdzielczosc.rysuj(okno);
        przyciskSkalowanie.rysuj(okno);
        przyciskZapisz.rysuj(okno);
    }

    void rysujPauzy()
    {
        okno.draw(panelPauzy);
        okno.draw(tytulPauzy);
        przyciskWrocPauza.rysuj(okno);
        przyciskZapiszPauza.rysuj(okno);
        przyciskWyjdzPauza.rysuj(okno);
        okno.draw(statusPauzy);
    }

private:
    sf::Sprite tlo;
    float przesuniecieTla;
    int tloY;
    sf::Text tytul;

    sf::RectangleShape panelPomocy;
    sf::Text tytulPomocy;
    sf::Text tekstPomocy;
    przycisk przyciskWrocPomoc;

    // elementy ekranu ustawień
    sf::RectangleShape panelUstawien;
    sf::Text tytulUstawien;
    przycisk przyciskTrudnosc;
    przycisk przyciskRozdzielczosc;
    przycisk przyciskSkalowanie;
    przycisk przyciskZapisz;

    // elementy ekranu pauzy
    sf::RectangleShape panelPauzy;
    sf::Text tytulPauzy;
    sf::Text statusPauzy;
    przycisk przyciskWrocPauza;
    przycisk przyciskZapiszPauza;
    przycisk przyciskWyjdzPauza;

    sf::String etykietaTrudnosci() const
    {
        if (cfg.trudnosc == Trudnosc::Latwy)  return U"Trudność: Łatwy";
        if (cfg.trudnosc == Trudnosc::Trudny) return U"Trudność: Trudny";
        return U"Trudność: Średni";
    }

    sf::String etykietaRozdzielczosci() const
    {
        if (cfg.rozdzielczosc == Rozdzielczosci::R_1280x720)  return U"Okno: 1280x720";
        if (cfg.rozdzielczosc == Rozdzielczosci::R_1920x1080) return U"Okno: 1920x1080";
        return U"Okno: 800x600";
    }

    sf::String etykietaSkalowania() const
    {
        if (cfg.skalowanie == Tryb_Skalowania::ROZCIAGNIETE)
            return U"Skalowanie: Rozciągnięte";
        return U"Skalowanie: Dopasowane (pasy)";
    }

    void odswiezPrzyciskiUstawien()
    {
        przyciskTrudnosc = przycisk(czcionka, etykietaTrudnosci(), SZEROKOSC / 2.f, 220.f, 440.f, 56.f);
        przyciskRozdzielczosc = przycisk(czcionka, etykietaRozdzielczosci(), SZEROKOSC / 2.f, 295.f, 440.f, 56.f);
        przyciskSkalowanie = przycisk(czcionka, etykietaSkalowania(), SZEROKOSC / 2.f, 370.f, 440.f, 56.f);
    }

    void zmienRozmiarOkna()
    {
        okno.create(sf::VideoMode({cfg.szerokoscOkna(), cfg.wysokoscOkna()}), "Gra statek ;)");
        okno.setFramerateLimit(60);
        zastosujWidok();
    }
};