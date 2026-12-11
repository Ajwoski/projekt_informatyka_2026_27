#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include "stale.h"
#include "statek.h"
#include "kometa.h"
#include "strzal.h"

namespace zderzenia
{
    inline void kolizjaKomet (kometa &a, kometa &b)
    {
        if(!a.czyAktywna() || !b.czyAktywna())
        return;

        if(a.getX() >= SZEROKOSC || b.getX() >= SZEROKOSC)
        return;

        float dx=b.srodekX() - a.srodekX();
        float dy=b.srodekY() - a.srodekY();
        float suma = a.getPromien() + b.getPromien();

        if(dx*dx + dy*dy >=suma*suma) //sprawdzenie na prędkościach, czy nie minęły się w tym samym czasie
        return;
        kometa &gorna = (dy >=0.f) ? a:b;
        kometa &dolna = (dy >=0.f) ? b:a;

        float wymagany = std::sqrt(std::max(0.f, suma*suma-dx*dx));
        float brak = wymagany - std::abs(dy) +0.5f;
        float gora= brak /2.f;
        float dol= brak /2.f;
        //powyzsze linie obliczają, ile trzeba przesunąć górną i dolną kometę, aby nie nachodziły na siebie
        float miejsceGora = gorna.getY();
        float miejsceDol = static_cast<float>(WYSOKOSC)-2.f*dolna.getPromien()-dolna.getY();
        if(gora >miejsceGora)
        {
            dol+=gora-miejsceGora;
            gora=miejsceGora;
        }
        gorna.ustawY(std::max(0.f,gorna.getY() - gora));
        dolna.ustawY(std::min(static_cast<float>(WYSOKOSC)-2.f*dolna.getPromien(), dolna.getY()+dol));
        
        if(gorna.getPredkoscY()>=dolna.getPredkoscY())
        {
            const float SPREZYSTOSC = 0.85f; //lekka strata energii
            float vGorna = std::abs(gorna.getPredkoscY()) * SPREZYSTOSC;
            float vDolna = std::abs(dolna.getPredkoscY()) * SPREZYSTOSC;
            if(vGorna <1.f) vGorna = 1.f;
            if(vDolna <1.f) vDolna = 1.f; //zabezpieczenie przed utratą całej predkosci
            gorna.ustawPredkoscY(-vGorna);
            dolna.ustawPredkoscY(vDolna);

        }
        a.odswiezKsztalt();
        b.odswiezKsztalt();

        
    }

    // kolizja statku z kometą
    inline void kolizjaStatekKometa(statek &gracz, kometa &k, bool &koniecGry, sf::Clock &zegarKoniec)
    {
        if (!k.czyAktywna() || gracz.nietykalny())
            return;

        if (gracz.granice().findIntersection(k.granice()))
        {
            k.dezaktywuj();
            if (gracz.trafiony())
            {
                koniecGry = true;
                zegarKoniec.restart();
            }
        }
    }

    // kolizja strzału z kometą: zwraca true, gdy doszło do trafienia
    inline bool kolizjaStrzalKometa(strzal &pocisk, kometa &k)
    {
        if (!pocisk.czyAktywny() || !k.czyAktywna())
            return false;

        if (pocisk.granice().findIntersection(k.granice()))
        {
            k.dezaktywuj();
            pocisk.dezaktywuj();
            return true;
        }
        return false;
    }
}