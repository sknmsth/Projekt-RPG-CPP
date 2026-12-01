#include "Postac.h"
#include <stdexcept>

Postac::Postac()
    : nazwa("Bezimienny"), hp(100), maxHp(100) {}

Postac::Postac(const std::string& n, int maksymalneHp)
    : nazwa(n), hp(maksymalneHp), maxHp(maksymalneHp) {
    if (nazwa.empty()) {
        throw std::invalid_argument("Nazwa postaci nie moze byc pusta");
    }
    if (maxHp <= 0) {
        throw std::invalid_argument("Maksymalne HP musi byc dodatnie");
    }
}

std::string Postac::getNazwa() const {
    return nazwa;
}

int Postac::getHp() const {
    return hp;
}

int Postac::getMaxHp() const {
    return maxHp;
}

bool Postac::czyZyje() const {
    return hp > 0;
}

void Postac::setNazwa(const std::string& nowaNazwa) {
    if (nowaNazwa.empty()) {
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