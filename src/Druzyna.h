#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Postac.h"
#include "Przedmiot.h"

class Druzyna {
    private:
        std::string nazwa;
        std::vector<std::unique_ptr<Postac>> bohaterowie;
        std::vector<Przedmiot> ekwipunek;
        size_t aktywnyIndeks;
        int pozostaleOdpoczynki;

    public:
        static constexpr size_t MAX_ROZMIAR = 3;
        static constexpr int MAX_ODPOCZYNKOW = 1;

        Druzyna();
        Druzyna(const std::string& nazwaDruzyny);

        static std::unique_ptr<Postac> stworzBohatera(int numerKlasy, const std::string& imie = "");

        std::string getNazwa() const;
        void setNazwa(const std::string& nowaNazwa);

        size_t getLiczbaBohaterow() const;
        size_t getLiczbaPrzedmiotow() const;
        size_t getAktywnyIndeks() const;
        int getPozostaleOdpoczynki() const;

        Postac& getAktywnyBohater();
        const Postac& getAktywnyBohater() const;
        Postac& getBohater(size_t indeks);
        const Postac& getBohater(size_t indeks) const;
        const Przedmiot& getPrzedmiot(size_t indeks) const;

        void dodajBohatera(std::unique_ptr<Postac> bohater);
        void usunBohatera(size_t indeks);
        void zamienBohateraWSkladzie(size_t indeks, std::unique_ptr<Postac> nowyBohater);
        Postac* znajdzBohatera(const std::string& imie) const;
        void zmienNazweBohatera(size_t indeks, const std::string& nowaNazwa);

        Druzyna& operator+=(const Przedmiot& p);
        void usunPrzedmiot(size_t indeks);
        Przedmiot* znajdzPrzedmiot(const std::string& nazwaPrzedmiotu);
        void ulepszPrzedmiot(size_t indeks, int bonusLeczenia, int bonusObrazen);
        Przedmiot zuzyjPrzedmiot(size_t indeks);

        void zmienAktywnego(size_t indeks);
        bool przelaczNaKolejnegoZywego();
        void karaZaPerswazje(int procent = 10);
        void odpocznijWObozie();
        void resetujOdpoczynki();

        bool czyKtosZyje() const;
        int getSredniPoziom() const;
};