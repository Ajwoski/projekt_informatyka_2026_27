#pragma once
#include <SFML/Graphics.hpp>

// kratery (liczone od srodka komety)
struct krater
{
    float dx, dy, promien;
    sf::CircleShape ksztalt;

    krater(float dx, float dy, float promien, sf::Color kolor)
        : dx(dx), dy(dy), promien(promien), ksztalt(promien)
    {
        ksztalt.setFillColor(kolor);
    }
};