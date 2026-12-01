#include "KlasyBohaterow.h"
#include <stdexcept>
#include <random>

static int losujZakres(int minVal, int maxVal) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(gen);
}

Wojownik::Wojownik()
    : Postac("Wojownik", "wojownik", 130), sila(16), pancerz(6) {}

Wojownik::Wojownik(const std::string& n, int maksymalneHp, int s, int p)
    : Postac(n, "wojownik", maksymalneHp), sila(s), pancerz(p) {
    if (sila < 0 || pancerz < 0) {
        throw std::invalid_argument("Statystyki wojownika nie moga byc ujemne");
    }
}

int Wojownik::getSila() const { return sila; }
int Wojownik::getPancerz() const { return pancerz; }

void Wojownik::otrzymajObrazenia(int obrazenia) {
    if (obrazenia < 0) {
        throw std::invalid_argument("Obrazenia nie moga byc ujemne");
    }
    if (obrazenia == 0) {
        return;
    }
    int poPancerzu = obrazenia - pancerz;
    if (poPancerzu < 1) {
        poPancerzu = 1;
    }
    Postac::otrzymajObrazenia(poPancerzu);
}

int Wojownik::atakuj() const { return sila * 2; }
int Wojownik::mocPerswazji() const { return 8 + poziom * 2; }

void Wojownik::awansujStatystyki() {
    sila += 3;
    pancerz += 2;
}

std::string Wojownik::getNazwaKlasy() const { return "Wojownik"; }

void Wojownik::wypisz(std::ostream& os) const {
    os << nazwa << " [Wojownik | LVL " << poziom << "] HP: " << hp << "/" << maxHp
       << " | Sila: " << sila << " | Pancerz: " << pancerz;
}

Mag::Mag()
    : Postac("Mag", "mag", 90), moc(18), inteligencja(16) {}

Mag::Mag(const std::string& n, int maksymalneHp, int m, int intel)
    : Postac(n, "mag", maksymalneHp), moc(m), inteligencja(intel) {
    if (moc < 0 || inteligencja < 0) {
        throw std::invalid_argument("Statystyki maga nie moga byc ujemne");
    }
}

int Mag::getMoc() const { return moc; }
int Mag::getInteligencja() const { return inteligencja; }

int Mag::atakuj() const { return moc * 2 + inteligencja / 2; }
int Mag::mocPerswazji() const { return inteligencja * 2; }

void Mag::awansujStatystyki() {
    moc += 4;
    inteligencja += 3;
}

std::string Mag::getNazwaKlasy() const { return "Mag"; }

void Mag::wypisz(std::ostream& os) const {
    os << nazwa << " [Mag | LVL " << poziom << "] HP: " << hp << "/" << maxHp
       << " | Moc: " << moc << " | Inteligencja: " << inteligencja;
}

Zlodziej::Zlodziej()
    : Postac("Zlodziej", "zlodziej", 100), zrecznosc(17), szczescie(14) {}

Zlodziej::Zlodziej(const std::string& n, int maksymalneHp, int zrecz, int szcz)
    : Postac(n, "zlodziej", maksymalneHp), zrecznosc(zrecz), szczescie(szcz) {
    if (zrecznosc < 0 || szczescie < 0) {
        throw std::invalid_argument("Statystyki zlodzieja nie moga byc ujemne");
    }
}

int Zlodziej::getZrecznosc() const { return zrecznosc; }
int Zlodziej::getSzczescie() const { return szczescie; }

void Zlodziej::otrzymajObrazenia(int obrazenia) {
    if (obrazenia < 0) {
        throw std::invalid_argument("Obrazenia nie moga byc ujemne");
    }
    int szansaUniku = zrecznosc;
    if (szansaUniku > 45) {
        szansaUniku = 45;
    }
    if (losujZakres(1, 100) <= szansaUniku) {
        return;
    }
    Postac::otrzymajObrazenia(obrazenia);
}

int Zlodziej::atakuj() const {
    int bazowe = zrecznosc * 2;
    int szansaKryt = szczescie * 2;
    if (szansaKryt > 60) {
        szansaKryt = 60;
    }
    if (losujZakres(1, 100) <= szansaKryt) {
        return (bazowe * 3) / 2;
    }
    return bazowe;
}

int Zlodziej::mocPerswazji() const { return zrecznosc + szczescie; }

void Zlodziej::awansujStatystyki() {
    zrecznosc += 3;
    szczescie += 2;
}

std::string Zlodziej::getNazwaKlasy() const { return "Zlodziej"; }

void Zlodziej::wypisz(std::ostream& os) const {
    os << nazwa << " [Zlodziej | LVL " << poziom << "] HP: " << hp << "/" << maxHp
       << " | Zrecznosc: " << zrecznosc << " | Szczescie: " << szczescie;
}

Kaplan::Kaplan()
    : Postac("Kaplan", "kaplan", 110), wiara(16), inteligencja(15) {}

Kaplan::Kaplan(const std::string& n, int maksymalneHp, int w, int intel)
    : Postac(n, "kaplan", maksymalneHp), wiara(w), inteligencja(intel) {
    if (wiara < 0 || inteligencja < 0) {
        throw std::invalid_argument("Statystyki kaplana nie moga byc ujemne");
    }
}

int Kaplan::getWiara() const { return wiara; }
int Kaplan::getInteligencja() const { return inteligencja; }

int Kaplan::atakuj() const { return wiara + inteligencja; }
int Kaplan::mocPerswazji() const { return wiara * 2 + inteligencja; }

void Kaplan::awansujStatystyki() {
    wiara += 3;
    inteligencja += 3;
}

std::string Kaplan::getNazwaKlasy() const { return "Kaplan"; }

void Kaplan::wypisz(std::ostream& os) const {
    os << nazwa << " [Kaplan | LVL " << poziom << "] HP: " << hp << "/" << maxHp
       << " | Wiara: " << wiara << " | Inteligencja: " << inteligencja;
}

Lucznik::Lucznik()
    : Postac("Lucznik", "lucznik", 105), sprawnosc(16), zrecznosc(16) {}

Lucznik::Lucznik(const std::string& n, int maksymalneHp, int spr, int zrecz)
    : Postac(n, "lucznik", maksymalneHp), sprawnosc(spr), zrecznosc(zrecz) {
    if (sprawnosc < 0 || zrecznosc < 0) {
        throw std::invalid_argument("Statystyki lucznika nie moga byc ujemne");
    }
}

int Lucznik::getSprawnosc() const { return sprawnosc; }
int Lucznik::getZrecznosc() const { return zrecznosc; }

int Lucznik::atakuj() const { return sprawnosc + zrecznosc + 6; }
int Lucznik::mocPerswazji() const { return sprawnosc + zrecznosc / 2; }

void Lucznik::awansujStatystyki() {
    sprawnosc += 3;
    zrecznosc += 3;
}

std::string Lucznik::getNazwaKlasy() const { return "Lucznik"; }

void Lucznik::wypisz(std::ostream& os) const {
    os << nazwa << " [Lucznik | LVL " << poziom << "] HP: " << hp << "/" << maxHp
       << " | Sprawnosc: " << sprawnosc << " | Zrecznosc: " << zrecznosc;
}

Gladiator::Gladiator()
    : Postac("Gladiator", "gladiator", 125), sila(17), furia(10) {}

Gladiator::Gladiator(const std::string& n, int maksymalneHp, int s, int f)
    : Postac(n, "gladiator", maksymalneHp), sila(s), furia(f) {
    if (sila < 0 || furia < 0) {
        throw std::invalid_argument("Statystyki gladiatora nie moga byc ujemne");
    }
}

int Gladiator::getSila() const { return sila; }
int Gladiator::getFuria() const { return furia; }

int Gladiator::atakuj() const {
    int brakujaceProcent = ((maxHp - hp) * 100) / maxHp;
    int bonusFurii = (furia * brakujaceProcent) / 50;
    return sila * 2 + bonusFurii;
}

int Gladiator::mocPerswazji() const { return sila + furia / 2; }

void Gladiator::awansujStatystyki() {
    sila += 3;
    furia += 3;
}

std::string Gladiator::getNazwaKlasy() const { return "Gladiator"; }

void Gladiator::wypisz(std::ostream& os) const {
    os << nazwa << " [Gladiator | LVL " << poziom << "] HP: " << hp << "/" << maxHp
       << " | Sila: " << sila << " | Furia: " << furia;
}

Bard::Bard()
    : Postac("Bard", "bard", 95), charyzma(20), zrecznosc(15) {}

Bard::Bard(const std::string& n, int maksymalneHp, int charz, int zrecz)
    : Postac(n, "bard", maksymalneHp), charyzma(charz), zrecznosc(zrecz) {
    if (charyzma < 0 || zrecznosc < 0) {
        throw std::invalid_argument("Statystyki barda nie moga byc ujemne");
    }
}

int Bard::getCharyzma() const { return charyzma; }
int Bard::getZrecznosc() const { return zrecznosc; }

void Bard::otrzymajObrazenia(int obrazenia) {
    if (obrazenia < 0) {
        throw std::invalid_argument("Obrazenia nie moga byc ujemne");
    }
    int szansaUniku = zrecznosc / 2;
    if (szansaUniku > 30) {
        szansaUniku = 30;
    }
    if (losujZakres(1, 100) <= szansaUniku) {
        return;
    }
    Postac::otrzymajObrazenia(obrazenia);
}

int Bard::atakuj() const { return zrecznosc + charyzma / 2; }
int Bard::mocPerswazji() const { return charyzma * 3 + zrecznosc; }

void Bard::awansujStatystyki() {
    charyzma += 4;
    zrecznosc += 2;
}

std::string Bard::getNazwaKlasy() const { return "Bard"; }

void Bard::wypisz(std::ostream& os) const {
    os << nazwa << " [Bard | LVL " << poziom << "] HP: " << hp << "/" << maxHp
       << " | Charyzma: " << charyzma << " | Zrecznosc: " << zrecznosc;
}