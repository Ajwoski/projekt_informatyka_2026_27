#pragma once
#include <vector>
#include <cmath>
#include <SFML/Graphics.hpp>
#include "stale.h"

class statek
{
private:
    float rozmiar;
    float x, y;
    float predkosc;
    int zycia;        // ile trafień statek jeszcze wytrzyma
    int nietykalnosc; // ile czasu niesmiertelnosci po trafieniu

    // cały statek to jeden obiekt
    sf::VertexArray ksztalt;

    // dodaje jeden trójkąt w danym kolorze do kształtu statku
    void trojkat(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Color kolor)
    {
        ksztalt.append(sf::Vertex{a, kolor});
        ksztalt.append(sf::Vertex{b, kolor});
        ksztalt.append(sf::Vertex{c, kolor});
    }

    // dodaje wypukły wielokąt (dzieli go na trójkąty, wszystkie od pierwszego punktu)
    void wielokat(const std::vector<sf::Vector2f> &punkty, sf::Color kolor)
    {
        for (std::size_t i = 1; i + 1 < punkty.size(); i++)
            trojkat(punkty[0], punkty[i], punkty[i + 1], kolor);
    }

public:
    statek(float rozmiar, float x, float y, int startoweZycia = ZYCIA_START)
    : rozmiar(rozmiar), x(x), y(y), predkosc(5.f), zycia(startoweZycia), nietykalnosc(0),
      ksztalt(sf::PrimitiveType::Triangles)
    {
        float s = rozmiar;

        //  silnik
        wielokat({{0.18f * s, 0.40f * s}, {0.18f * s, 0.60f * s}, {-0.25f * s, 0.50f * s}},
                 sf::Color(255, 140, 0));
        wielokat({{0.18f * s, 0.44f * s}, {0.18f * s, 0.56f * s}, {-0.02f * s, 0.50f * s}},
                 sf::Color(255, 230, 100));

        // skrzydla
        wielokat({{0.90f * s, 0.36f * s}, {0.35f * s, 0.00f * s}, {0.12f * s, 0.00f * s}, {0.35f * s, 0.38f * s}},
                 sf::Color(60, 120, 200));
        wielokat({{0.90f * s, 0.64f * s}, {0.35f * s, 1.00f * s}, {0.12f * s, 1.00f * s}, {0.35f * s, 0.62f * s}},
                 sf::Color(60, 120, 200));

        // kadłub
        wielokat({{0.15f * s, 0.34f * s}, {0.95f * s, 0.30f * s}, {1.50f * s, 0.50f * s},
                  {0.95f * s, 0.70f * s}, {0.15f * s, 0.66f * s}},
                 sf::Color(210, 215, 225));
        
        // pilot (kabina): koło złożone z 24 trójkątów
        const float PI = 3.14159265f;
        const int SEGMENTOW = 24;
        float r = 0.12f * s;
        sf::Vector2f srodek(0.74f * s, 0.50f * s);
        for (int i = 0; i < SEGMENTOW; i++)
        {
            float a1 = 2.f * PI * i / SEGMENTOW;
            float a2 = 2.f * PI * (i + 1) / SEGMENTOW;
            trojkat(srodek,
                    {srodek.x + r * std::cos(a1), srodek.y + r * std::sin(a1)},
                    {srodek.x + r * std::cos(a2), srodek.y + r * std::sin(a2)},
                    sf::Color(65, 253, 254));
        }
    }

    float getY() const { return y; }
    void ustawY(float noweY)
    {
        y = std::clamp(noweY, 0.f, static_cast<float>(WYSOKOSC) - rozmiar);
    }
    void ustawZycia(int noweZycia) { zycia = std::max(0, noweZycia); }

    

    void przesun()
    {
        // odliczanie nietykalności po trafieniu
        if (nietykalnosc > 0)
            nietykalnosc--;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
            y -= predkosc;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
            y += predkosc;

        if (y < 0.f)
            y = 0.f;
        if (y > WYSOKOSC - rozmiar)
            y = WYSOKOSC - rozmiar;
    }

    void rysuj(sf::RenderWindow &okno)
    {
        // w czasie nietykalności statek mruga
        if (nietykalnosc > 0 && (nietykalnosc / 6) % 2 == 0)
            return;

        // kształt jest zapisany względem punktu (0, 0), więc przesuwamy go na miejsce (x, y)
        sf::RenderStates stany;
        stany.transform.translate({x, y});
        okno.draw(ksztalt, stany);
    }

    bool nietykalny() const { return nietykalnosc > 0; }
    int ileZyc() const { return zycia; }


    sf::Vector2f punktWystrzalu() const
    {
        return {x + 1.55f * rozmiar + 4.f, y + 0.50f * rozmiar};
    }

    bool trafiony()
    {
        if (zycia == 0)
            return true; 
        zycia--;
        nietykalnosc = NIETYKALNOSC_KLATKI;
        return false;
    }

    // hitbox sam kadłub
    sf::FloatRect granice() const
    {
        return sf::FloatRect({x + 0.15f * rozmiar, y + 0.20f * rozmiar},
                             {1.35f * rozmiar, 0.60f * rozmiar});
    }
};