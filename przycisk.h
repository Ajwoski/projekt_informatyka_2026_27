#pragma once
#include <SFML/Graphics.hpp>

inline void wysrodkuj(sf::Text &tekst, float cx, float cy)
{
    sf::FloatRect ramka = tekst.getLocalBounds();
    tekst.setOrigin({ramka.position.x + ramka.size.x / 2.f,
                     ramka.position.y + ramka.size.y / 2.f});
    tekst.setPosition({cx, cy});
}

class przycisk
{
private:
    sf::RectangleShape tlo;
    sf::Text napis;
    sf::Color kolorNormalny;
    sf::Color kolorNajechany;

public:
    // (cx, cy) to ŚRODEK przycisku
    przycisk(const sf::Font &czcionka, const sf::String &tekst,
             float cx, float cy, float szerokosc, float wysokosc)
        : tlo({szerokosc, wysokosc}), napis(czcionka, tekst, 32),
          kolorNormalny(40, 60, 110), kolorNajechany(70, 110, 200)
    {
        tlo.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
        tlo.setPosition({cx, cy});
        tlo.setFillColor(kolorNormalny);
        tlo.setOutlineThickness(2.f);
        tlo.setOutlineColor(sf::Color(150, 180, 255));

        napis.setFillColor(sf::Color::White);
        wysrodkuj(napis, cx, cy);
    }

    // czy punkt (np. pozycja myszy) leży na przycisku
    bool czyNad(sf::Vector2f punkt) const
    {
        return tlo.getGlobalBounds().contains(punkt);
    }

    // podświetlenie po najechaniu
    void ustawNajechany(bool najechany)
    {
        tlo.setFillColor(najechany ? kolorNajechany : kolorNormalny);
    }

    void rysuj(sf::RenderWindow &okno)
    {
        okno.draw(tlo);
        okno.draw(napis);
    }
};