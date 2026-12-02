#include "Przedmiot.h"
#include <stdexcept>
#include <cctype>

static bool czySameSpacjePrzedmiot(const std::string& s) {
    for (size_t i = 0; i < s.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    return true;
}

Przedmiot::Przedmiot()
    : nazwa("Brak"), kategoria(Kategoria::MIKSTURA), leczenie(0), obrazenia(0), ilosc(0), poziomUlepszenia(0) {}

Przedmiot::Przedmiot(const std::string& n, Kategoria kat, int lecz, int obr, int il)
    : nazwa(n), kategoria(kat), leczenie(lecz), obrazenia(obr), ilosc(il), poziomUlepszenia(0) {
    if (nazwa.empty() || czySameSpacjePrzedmiot(nazwa)) {
        throw std::invalid_argument("Nazwa przedmiotu nie moze byc pusta");
    }
    if (leczenie < 0) {
        throw std::invalid_argument("Leczenie nie moze byc ujemne");
    }
    if (obrazenia < 0) {
        throw std::invalid_argument("Obrazenia nie moga byc ujemne");
    }
    if (ilosc < 0) {
        throw std::invalid_argument("Ilosc nie moze byc ujemna");
    }
}

const std::string& Przedmiot::getNazwa() const {
    return nazwa;
}

Kategoria Przedmiot::getKategoria() const {
    return kategoria;
}

int Przedmiot::getLeczenie() const {
    return leczenie;
}

int Przedmiot::getObrazenia() const {
    return obrazenia;
}

int Przedmiot::getIlosc() const {
    return ilosc;
}

int Przedmiot::getPoziomUlepszenia() const {
    return poziomUlepszenia;
}

void Przedmiot::podniesPoziomUlepszenia() {
    if (poziomUlepszenia >= MAX_POZIOM_ULEPSZENIA) {
        throw std::runtime_error("Przedmiot ma juz maksymalny poziom ulepszenia");
    }
    ++poziomUlepszenia;
}

void Przedmiot::setIlosc(int nowaIlosc) {
    if (nowaIlosc < 0) {
        throw std::invalid_argument("Ilosc nie moze byc ujemna");
    }
    ilosc = nowaIlosc;
}

void Przedmiot::setLeczenie(int noweLeczenie) {
    if (noweLeczenie < 0) {
        throw std::invalid_argument("Leczenie nie moze byc ujemne");
    }
    leczenie = noweLeczenie;
}

void Przedmiot::setObrazenia(int noweObrazenia) {
    if (noweObrazenia < 0) {
        throw std::invalid_argument("Obrazenia nie moga byc ujemne");
    }
    obrazenia = noweObrazenia;
}

bool Przedmiot::operator==(const Przedmiot& inny) const {
    return nazwa == inny.nazwa;
}

std::ostream& operator<<(std::ostream& os, const Przedmiot& p) {
    std::string nazwaKat;
    switch (p.kategoria) {
        case Kategoria::MIKSTURA: nazwaKat = "MIKSTURA"; break;
        case Kategoria::ZYWNOSC: nazwaKat = "ZYWNOSC"; break;
        case Kategoria::ZWOJ: nazwaKat = "ZWOJ"; break;
    }
    os << p.nazwa << " [" << nazwaKat << "]";
    if (p.leczenie > 0) {
        os << " | +" << p.leczenie << " HP";
    }
    if (p.obrazenia > 0) {
        os << " | " << p.obrazenia << " DMG";
    }
    if (p.poziomUlepszenia > 0) {
        os << " [ULEP. " << p.poziomUlepszenia << "/" << Przedmiot::MAX_POZIOM_ULEPSZENIA << "]";
    }
    os << " (x" << p.ilosc << ")";
    return os;
}