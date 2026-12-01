#pragma once
#include <string>
#include <ostream>

class Postac {
    protected:
        std::string nazwa;
        int hp, maxHp;

    public:
        Postac();
        Postac(const std::string& n, int maksymalneHp);
        virtual ~Postac() = default;

        std::string getNazwa() const;
        int getHp() const;
        int getMaxHp() const;
        bool czyZyje() const;

        void setNazwa(const std::string& nowaNazwa);
        void ulecz(int punkty);
        void utracProcentHp(int procent);

        virtual void otrzymajObrazenia(int obrazenia);
        virtual int atakuj() const = 0;
        virtual int mocPerswazji() const = 0;
        virtual void wypisz(std::ostream& os) const = 0;

        friend std::ostream& operator<<(std::ostream& os, const Postac& p);
};