#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>

// domyślne ustawienia (wirtualna plansza 800x600)
const int SZEROKOSC = 800;
const int WYSOKOSC = 600;
const int ZYCIA_START = 2;          // tyle razy statek bedzie trafiony bez skutku
const int NIETYKALNOSC_KLATKI = 90; // przez ok. 1,5 s statek jest nietykalny
const float PREDKOSC_STRZALU = 11.f;

enum class Trudnosc
{
    Latwy,
    Sredni,
    Trudny
};

enum class Rozdzielczosci
{
    R_800x600,
    R_1280x720,
    R_1920x1080
};

enum class Tryb_Skalowania
{
    DOPASOWANE,   // zachowa proporcje 4:3 (pasy po bokach)
    ROZCIAGNIETE  // wypelni calosc
};

struct Konfiguracja
{
    Trudnosc trudnosc = Trudnosc::Sredni;
    Rozdzielczosci rozdzielczosc = Rozdzielczosci::R_800x600;
    Tryb_Skalowania skalowanie = Tryb_Skalowania::DOPASOWANE;

    unsigned int szerokoscOkna() const
    {
        switch (rozdzielczosc)
        {
            case Rozdzielczosci::R_1280x720:  return 1280u;
            case Rozdzielczosci::R_1920x1080: return 1920u;
            case Rozdzielczosci::R_800x600:
            default:                          return 800u;
        }
    }

    unsigned int wysokoscOkna() const
    {
        switch (rozdzielczosc)
        {
            case Rozdzielczosci::R_1280x720:  return 720u;
            case Rozdzielczosci::R_1920x1080: return 1080u;
            case Rozdzielczosci::R_800x600:
            default:                          return 600u;
        }
    }

    int liczbaZyc() const
    {
        switch (trudnosc)
        {
            case Trudnosc::Latwy:   return 3;
            case Trudnosc::Trudny:  return 1;
            case Trudnosc::Sredni:
            default:                return ZYCIA_START;
        }
    }

    float mnoznik_V_komet() const
    {
        switch (trudnosc)
        {
            case Trudnosc::Latwy:   return 0.75f;
            case Trudnosc::Trudny:  return 1.35f;
            case Trudnosc::Sredni:
            default:                return 1.0f;
        }
    }

    float mnoznikOdstepuFal() const
    {
        switch (trudnosc)
        {
            case Trudnosc::Latwy:   return 1.35f; // rzadsze fale
            case Trudnosc::Trudny:  return 0.65f; // częstsze fale
            case Trudnosc::Sredni:
            default:                return 1.0f;
        }
    }
};

inline std::string trudnosc_tekst(Trudnosc t)
{
    switch (t)
    {
        case Trudnosc::Latwy:   return "Latwy";
        case Trudnosc::Trudny:  return "Trudny";
        case Trudnosc::Sredni:
        default:                return "Sredni";
    }
}

inline Trudnosc tekst_trudnosc(const std::string &s)
{
    if (s == "Latwy")  return Trudnosc::Latwy;
    if (s == "Trudny") return Trudnosc::Trudny;
    return Trudnosc::Sredni;
}

inline std::string rozdzielczosc_tekst(Rozdzielczosci r)
{
    switch (r)
    {
        case Rozdzielczosci::R_1280x720:  return "1280x720";
        case Rozdzielczosci::R_1920x1080: return "1920x1080";
        case Rozdzielczosci::R_800x600:
        default:                          return "800x600";
    }
}

inline Rozdzielczosci tekst_rozdzielczosc(const std::string &s)
{
    if (s == "1280x720")  return Rozdzielczosci::R_1280x720;
    if (s == "1920x1080") return Rozdzielczosci::R_1920x1080;
    return Rozdzielczosci::R_800x600;
}

inline std::string skalowanie_tekst(Tryb_Skalowania s)
{
    return (s == Tryb_Skalowania::ROZCIAGNIETE) ? "ROZCIAGNIETE" : "DOPASOWANE";
}

inline Tryb_Skalowania tekst_skalowanie(const std::string &s)
{
    if (s == "ROZCIAGNIETE") return Tryb_Skalowania::ROZCIAGNIETE;
    return Tryb_Skalowania::DOPASOWANE;
}

inline bool zapiszUstawienia(const Konfiguracja &cfg, const std::string &sciezka = "ustawienia.cfg")
{
    std::ofstream plik(sciezka, std::ios::trunc);
    if (!plik.is_open())
        return false;

    plik << "trudnosc=" << trudnosc_tekst(cfg.trudnosc) << "\n";
    plik << "rozdzielczosc=" << rozdzielczosc_tekst(cfg.rozdzielczosc) << "\n";
    plik << "skalowanie=" << skalowanie_tekst(cfg.skalowanie) << "\n";

    return plik.good();
}

// odczyt z pliku lub utworzenie nowego
inline Konfiguracja wczytajUstawienia(const std::string &sciezka = "ustawienia.cfg")
{
    Konfiguracja cfg;
    std::ifstream plik(sciezka);

    if (!plik.is_open())
    {
        // Pierwsze uruchomienie tworzy plik domyślny
        zapiszUstawienia(cfg, sciezka);
        return cfg;
    }

    std::string linia;
    while (std::getline(plik, linia))
    {
        // Usuwa ewentualny znak '\r'
        if (!linia.empty() && linia.back() == '\r')
            linia.pop_back();

        auto eq = linia.find('=');
        if (eq == std::string::npos)
            continue;

        std::string klucz = linia.substr(0, eq);
        std::string wartosc = linia.substr(eq + 1);

        if (klucz == "trudnosc")
            cfg.trudnosc = tekst_trudnosc(wartosc);
        else if (klucz == "rozdzielczosc")
            cfg.rozdzielczosc = tekst_rozdzielczosc(wartosc);
        else if (klucz == "skalowanie")
            cfg.skalowanie = tekst_skalowanie(wartosc);
    }

    return cfg;
}