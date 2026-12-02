#pragma once
#include <string>
#include <ostream>
#include <vector>

struct Umiejetnosc {
    std::string nazwa;
    int wymaganyPoziom;
    std::string opis;
};

struct WynikAtaku {
    int obrazenia;
    int leczenie;
    std::string nazwaAtaku;
};

class Postac {
    protected:
        std::string nazwa;
        std::string idSprite;
        int hp, maxHp;
        int poziom, exp, expDoAwansu;

    public:
        Postac();
        Postac(const std::string& n, const std::string& sprite, int maksymalneHp, int lvl = 1);
        virtual ~Postac() = default;

        std::string getNazwa() const;
        std::string getIdSprite() const;
        int getHp() const;
        int getMaxHp() const;
        int getPoziom() const;
        int getExp() const;
        int getExpDoAwansu() const;
        bool czyZyje() const;

        void setNazwa(const std::string& nowaNazwa);
        void ulecz(int punkty);
        void utracProcentHp(int procent);
        void dodajExp(int punkty);

        virtual void otrzymajObrazenia(int obrazenia);
        virtual int atakuj() const = 0;
        virtual std::vector<Umiejetnosc> getUmiejetnosci() const;
        virtual WynikAtaku uzyjUmiejetnosci(size_t indeks) const;
        virtual int mocPerswazji() const = 0;
        virtual void awansujStatystyki() = 0;
        virtual std::string getNazwaKlasy() const = 0;
        virtual void wypisz(std::ostream& os) const = 0;

        friend std::ostream& operator<<(std::ostream& os, const Postac& p);
};