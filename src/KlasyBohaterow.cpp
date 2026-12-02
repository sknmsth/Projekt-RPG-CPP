#include "KlasyBohaterow.h"
#include <stdexcept>
#include <random>

static int losujZakres(int minVal, int maxVal) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(gen);
}

static void sprawdzOdblokowanie(size_t indeks, int poziom, const std::vector<Umiejetnosc>& lista) {
    if (indeks >= lista.size()) {
        throw std::out_of_range("Niepoprawny indeks umiejetnosci");
    }
    if (poziom < lista[indeks].wymaganyPoziom) {
        throw std::runtime_error("Wymagany poziom " + std::to_string(lista[indeks].wymaganyPoziom) + " dla: " + lista[indeks].nazwa);
    }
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

std::vector<Umiejetnosc> Wojownik::getUmiejetnosci() const {
    return {
        {"Ciecie Mieczem", 1, "DMG"},
        {"Uderzenie Tarcza", 2, "DMG + Leczenie"},
        {"Potezny Zamach", 3, "Wielki DMG"}
    };
}

WynikAtaku Wojownik::uzyjUmiejetnosci(size_t indeks) const {
    auto lista = getUmiejetnosci();
    sprawdzOdblokowanie(indeks, poziom, lista);
    if (indeks == 0) {
        return {atakuj(), 0, lista[0].nazwa};
    }
    if (indeks == 1) {
        return {sila + pancerz * 2, pancerz * 2, lista[1].nazwa};
    }
    return {sila * 3, 0, lista[2].nazwa};
}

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

std::vector<Umiejetnosc> Mag::getUmiejetnosci() const {
    return {
        {"Magiczny Pocisk", 1, "DMG"},
        {"Wyssanie Many", 2, "DMG + Leczenie"},
        {"Kula Ognia", 3, "Wielki DMG"}
    };
}

WynikAtaku Mag::uzyjUmiejetnosci(size_t indeks) const {
    auto lista = getUmiejetnosci();
    sprawdzOdblokowanie(indeks, poziom, lista);
    if (indeks == 0) {
        return {atakuj(), 0, lista[0].nazwa};
    }
    if (indeks == 1) {
        return {moc + inteligencja, inteligencja, lista[1].nazwa};
    }
    return {moc * 3 + inteligencja, 0, lista[2].nazwa};
}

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

std::vector<Umiejetnosc> Zlodziej::getUmiejetnosci() const {
    return {
        {"Szybkie Pchniecie", 1, "DMG + Szansa Kryt"},
        {"Zatrute Ostrze", 2, "Pewny wysoki DMG"},
        {"Cios w Plecy", 3, "Krytyczny DMG"}
    };
}

WynikAtaku Zlodziej::uzyjUmiejetnosci(size_t indeks) const {
    auto lista = getUmiejetnosci();
    sprawdzOdblokowanie(indeks, poziom, lista);
    if (indeks == 0) {
        return {atakuj(), 0, lista[0].nazwa};
    }
    if (indeks == 1) {
        return {zrecznosc * 2 + szczescie, 0, lista[1].nazwa};
    }
    int bazowe = zrecznosc * 3 + szczescie;
    if (losujZakres(1, 100) <= 70) {
        return {(bazowe * 3) / 2, 0, lista[2].nazwa};
    }
    return {bazowe, 0, lista[2].nazwa};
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

std::vector<Umiejetnosc> Kaplan::getUmiejetnosci() const {
    return {
        {"Uderzenie Laska", 1, "DMG"},
        {"Swiete Leczenie", 2, "Leczenie + DMG"},
        {"Gniew Niebios", 3, "Wielki DMG + HP"}
    };
}

WynikAtaku Kaplan::uzyjUmiejetnosci(size_t indeks) const {
    auto lista = getUmiejetnosci();
    sprawdzOdblokowanie(indeks, poziom, lista);
    if (indeks == 0) {
        return {atakuj(), 0, lista[0].nazwa};
    }
    if (indeks == 1) {
        return {wiara, wiara * 2 + inteligencja, lista[1].nazwa};
    }
    return {wiara * 2 + inteligencja * 2, wiara, lista[2].nazwa};
}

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

std::vector<Umiejetnosc> Lucznik::getUmiejetnosci() const {
    return {
        {"Celny Strzal", 1, "DMG"},
        {"Podwojna Strzala", 2, "Wysoki DMG"},
        {"Deszcz Strzal", 3, "Wielki DMG"}
    };
}

WynikAtaku Lucznik::uzyjUmiejetnosci(size_t indeks) const {
    auto lista = getUmiejetnosci();
    sprawdzOdblokowanie(indeks, poziom, lista);
    if (indeks == 0) {
        return {atakuj(), 0, lista[0].nazwa};
    }
    if (indeks == 1) {
        return {((sprawnosc + zrecznosc) * 3) / 2, 0, lista[1].nazwa};
    }
    return {(sprawnosc + zrecznosc) * 2 + 10, 0, lista[2].nazwa};
}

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

std::vector<Umiejetnosc> Gladiator::getUmiejetnosci() const {
    return {
        {"Cios Areny", 1, "DMG + Furia"},
        {"Krwawy Szal", 2, "DMG + Leczenie"},
        {"Egzekucja", 3, "Wielki DMG"}
    };
}

WynikAtaku Gladiator::uzyjUmiejetnosci(size_t indeks) const {
    auto lista = getUmiejetnosci();
    sprawdzOdblokowanie(indeks, poziom, lista);
    if (indeks == 0) {
        return {atakuj(), 0, lista[0].nazwa};
    }
    if (indeks == 1) {
        return {atakuj() + furia, furia * 2, lista[1].nazwa};
    }
    return {(atakuj() * 3) / 2 + sila, 0, lista[2].nazwa};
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

std::vector<Umiejetnosc> Bard::getUmiejetnosci() const {
    return {
        {"Akord Dyskomfortu", 1, "DMG"},
        {"Piesn Odnowy", 2, "DMG + Leczenie"},
        {"Finalna Ballada", 3, "Wielki DMG"}
    };
}

WynikAtaku Bard::uzyjUmiejetnosci(size_t indeks) const {
    auto lista = getUmiejetnosci();
    sprawdzOdblokowanie(indeks, poziom, lista);
    if (indeks == 0) {
        return {atakuj(), 0, lista[0].nazwa};
    }
    if (indeks == 1) {
        return {zrecznosc, charyzma * 2, lista[1].nazwa};
    }
    return {charyzma * 2 + zrecznosc * 2, 0, lista[2].nazwa};
}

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