#include "Postac.h"
#include <stdexcept>
#include <cctype>

static bool czySameSpacje(const std::string& s) {
    for (size_t i = 0; i < s.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    return true;
}

Postac::Postac()
    : nazwa("Bezimienny"), idSprite("default"), hp(100), maxHp(100), poziom(1), exp(0), expDoAwansu(100) {}

Postac::Postac(const std::string& n, const std::string& sprite, int maksymalneHp, int lvl)
    : nazwa(n), idSprite(sprite), hp(maksymalneHp), maxHp(maksymalneHp), poziom(lvl), exp(0), expDoAwansu(lvl * 100) {
    if (nazwa.empty() || czySameSpacje(nazwa)) {
        throw std::invalid_argument("Nazwa postaci nie moze byc pusta");
    }
    if (idSprite.empty()) {
        throw std::invalid_argument("ID sprite nie moze byc puste");
    }
    if (maxHp <= 0) {
        throw std::invalid_argument("Maksymalne HP musi byc dodatnie");
    }
    if (poziom <= 0) {
        throw std::invalid_argument("Poziom musi byc dodatni");
    }
}

std::string Postac::getNazwa() const { return nazwa; }
std::string Postac::getIdSprite() const { return idSprite; }
int Postac::getHp() const { return hp; }
int Postac::getMaxHp() const { return maxHp; }
int Postac::getPoziom() const { return poziom; }
int Postac::getExp() const { return exp; }
int Postac::getExpDoAwansu() const { return expDoAwansu; }
bool Postac::czyZyje() const { return hp > 0; }

void Postac::setNazwa(const std::string& nowaNazwa) {
    if (nowaNazwa.empty() || czySameSpacje(nowaNazwa)) {
        throw std::invalid_argument("Nazwa postaci nie moze byc pusta");
    }
    nazwa = nowaNazwa;
}

void Postac::ulecz(int punkty) {
    if (punkty < 0) {
        throw std::invalid_argument("Punkty leczenia nie moga byc ujemne");
    }
    hp += punkty;
    if (hp > maxHp) {
        hp = maxHp;
    }
}

void Postac::utracProcentHp(int procent) {
    if (procent < 0 || procent > 100) {
        throw std::invalid_argument("Procent musi byc z zakresu 0-100");
    }
    if (hp <= 0 || procent == 0) {
        return;
    }
    int strata = (hp * procent) / 100;
    if (strata == 0) {
        strata = 1;
    }
    hp -= strata;
    if (hp < 0) {
        hp = 0;
    }
}

void Postac::dodajExp(int punkty) {
    if (punkty < 0) {
        throw std::invalid_argument("EXP nie moze byc ujemny");
    }
    exp += punkty;
    while (exp >= expDoAwansu) {
        exp -= expDoAwansu;
        poziom++;
        expDoAwansu = poziom * 100;
        maxHp += 15;
        hp += 15;
        if (hp > maxHp) {
            hp = maxHp;
        }
        awansujStatystyki();
    }
}

void Postac::otrzymajObrazenia(int obrazenia) {
    if (obrazenia < 0) {
        throw std::invalid_argument("Obrazenia nie moga byc ujemne");
    }
    hp -= obrazenia;
    if (hp < 0) {
        hp = 0;
    }
}

std::vector<Umiejetnosc> Postac::getUmiejetnosci() const {
    return {
        {"Atak podstawowy", 1, "Standardowy cios"}
    };
}

WynikAtaku Postac::uzyjUmiejetnosci(size_t indeks) const {
    if (indeks != 0) {
        throw std::out_of_range("Niepoprawny indeks umiejetnosci");
    }
    return {atakuj(), 0, "Atak podstawowy"};
}

std::ostream& operator<<(std::ostream& os, const Postac& p) {
    p.wypisz(os);
    return os;
}