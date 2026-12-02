#pragma once
#include <string>
#include <vector>
#include "Druzyna.h"
#include "Przeciwnik.h"

enum class StanWalki {
    W_TRAKCIE,
    WYGRANA_WALKA,
    WYGRANA_PERSWAZJA,
    PRZEGRANA
};

class Walka {
    private:
        Druzyna& druzyna;
        Przeciwnik& przeciwnik;
        std::vector<int> zadaneObrazenia;
        StanWalki stan;
        int numerTury;
        bool nagrodaRozdana;

        std::string turaPrzeciwnika();
        std::string rozdzielExp();

    public:
        Walka(Druzyna& d, Przeciwnik& p);

        StanWalki getStan() const;
        bool czyZakonczona() const;
        int getNumerTury() const;
        const Przeciwnik& getPrzeciwnik() const;
        int getZadaneObrazenia(size_t indeksBohatera) const;

        std::string akcjaAtak(size_t indeksUmiejetnosci = 0);
        std::string akcjaUzyjPrzedmiotu(size_t indeksPrzedmiotu);
        std::string akcjaZmianaBohatera(size_t indeksBohatera);
        std::string akcjaPrzegadaj();
};