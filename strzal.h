#pragma once
#include <SFML/Graphics.hpp>
#include "stale.h"

class strzal
{
private:
    float x,y;
    float predkoscX;
    bool aktywny;
    sf::RectangleShape ksztalt;
    void odswiez()
    {
        ksztalt.setPosition({x,y});
    }
public:
    strzal ()
    : x(0.f), y(11.f), predkoscX(0.f), aktywny(false), ksztalt({20.f, 4.f})
    {
        ksztalt.setFillColor(sf::Color::Red);
        ksztalt.setOutlineThickness(1.f);
        ksztalt.setOutlineColor(sf::Color(81, 65, 79));
    }
    bool czyAktywny() const
    {
        return aktywny;
    }
    void dezaktywuj()
    {
        aktywny = false;
    }

    void wystrzel(float startX, float startY, float predkosc)
    {
        x = startX;
        y = startY - ksztalt.getSize().y / 2.f;
        predkoscX = 11.f;
        aktywny = true;
        odswiez();
    }
    void przesun()
    {
        if (!aktywny)
        {
            return;
        }
        x += predkoscX;
        if (x > SZEROKOSC +40.f || x<-40.f)
        aktywny = false;
        odswiez();
    }
    void rysuj(sf::RenderWindow &okno)
    {
        if(!aktywny)
        {
            return;
        }
        okno.draw(ksztalt);

    }
    sf::FloatRect granice() const
    {
        return ksztalt.getGlobalBounds();
    }
};