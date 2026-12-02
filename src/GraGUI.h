#pragma once
#include <raylib.h>
#include <string>
#include <map>
#include <memory>
#include "Druzyna.h"
#include "Przeciwnik.h"
#include "Walka.h"
#include "Timer.h"

enum class EkranGry {
    MENU_GLOWNE,
    WYBOR_DRUZYNY,
    OBOZ,
    LOADING,
    WALKA,
    KONIEC
};

enum class PodmenuWalki {
    GLOWNE,
    ATAKI,
    PRZEDMIOTY,
    ZMIANA_BOHATERA
};

class GraGUI {
    private:
        Druzyna druzyna;
        Timer timer;
        std::unique_ptr<Przeciwnik> aktualnyPrzeciwnik;
        std::unique_ptr<Walka> aktualnaWalka;
        std::map<std::string, Texture2D> tekstury;

        EkranGry ekran;
        EkranGry nastepnyEkranPoLoading;
        PodmenuWalki podmenuWalki;

        int aktualnyEtap;
        int numerWalkiWEtapie;
        size_t wybranySlotOboz;
        size_t wybranyPrzedmiotOboz;
        float czasLoading;
        float maxCzasLoading;
        float animAtakBohater;
        float animObrazeniaBohater;
        float animAtakWrog;
        float animObrazeniaWrog;
        bool wygranaGra;
        bool zamknijGre;

        std::string tekstLoading;
        std::string logWalki;
        std::string komunikatStatus;
        std::string komunikatBlad;
        std::string buforTekstu;

        void wczytajWszystkieTekstury();
        void wczytajTeksture(const std::string& id);
        void zwolnijTekstury();

        void resetujGre();
        void uruchomLoading(const std::string& tekst, float sekundy, EkranGry cel);
        void rozpocznijKolejnaWalke();
        void przyznajLupPoWalce();
        void obsluzKlawiatureTekstu();

        void rysujTekst(const char* tekst, int x, int y, int rozmiar, Color kolor) const;
        bool rysujPrzycisk(Rectangle prostokat, const std::string& tekst, Color bazowy, Color najazd, int rozmiarCzcionki = 20) const;
        void rysujPasek(Rectangle prostokat, int wartosc, int maksimum, Color wypelnienie, Color tlo) const;
        void rysujTekstZawijany(const std::string& tekst, int x, int y, int maxSzerokosc, int rozmiar, Color kolor) const;
        void rysujSpriteLubPlaceholder(const std::string& id, Rectangle obszar, Color kolorZastepczy, Color tint = WHITE) const;

        std::string opisEtapu(int etap) const;
        std::string nazwaTlaEtapu(int etap) const;
        Color kolorTlaEtapu(int etap) const;

        void aktualizujIRysujMenu();
        void aktualizujIRysujWyborDruzyny();
        void aktualizujIRysujOboz();
        void aktualizujIRysujLoading();
        void aktualizujIRysujWalke();
        void aktualizujIRysujKoniec();

    public:
        GraGUI();
        void uruchom();
};