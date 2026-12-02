#include "Postac.h"
#include <stdexcept>

Postac::Postac()
    : nazwa("Bezimienny"), idSprite("default"), hp(100), maxHp(100), poziom(1), exp(0), expDoAwansu(100) {}

Postac::Postac(const std::string& n, const std::string& sprite, int maksymalneHp, int lvl)
    : nazwa(n), idSprite(sprite), hp(maksymalneHp), maxHp(maksymalneHp), poziom(lvl), exp(0), expDoAwansu(lvl * 100) {
    if (nazwa.empty()) {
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

const std::string& Postac::getNazwa() const {
    return nazwa;
}

const std::string& Postac::getIdSprite() const {
    return idSprite;
}

int Postac::getHp() const {
    return hp;
}

int Postac::getMaxHp() const {
    return maxHp;
}

int Postac::getPoziom() const {
    return poziom;
}

int Postac::getExp() const {
    return exp;
}

int Postac::getExpDoAwansu() const {
    return expDoAwansu;
}

bool Postac::czyZyje() const {
    return hp > 0;
}

void Postac::setNazwa(const std::string& nowaNazwa) {
    if (nowaNazwa.find_first_not_of(' ') == std::string::npos) {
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
        if (czyZyje()) {
            hp = maxHp;   // pelne leczenie tylko dla zywych - poleglego awans nie wskrzesza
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

std::ostream& operator<<(std::ostream& os, const Postac& p) {
    p.wypisz(os);
    return os;
}