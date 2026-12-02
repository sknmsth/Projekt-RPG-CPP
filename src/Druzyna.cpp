#include "Druzyna.h"
#include "KlasyBohaterow.h"
#include <stdexcept>
#include <cctype>

static bool czySameSpacjeDruzyna(const std::string& s) {
    for (size_t i = 0; i < s.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    return true;
}

Druzyna::Druzyna()
    : nazwa("Druzyna Bohaterow"), aktywnyIndeks(0), pozostaleOdpoczynki(MAX_ODPOCZYNKOW) {}

Druzyna::Druzyna(const std::string& nazwaDruzyny)
    : nazwa(nazwaDruzyny), aktywnyIndeks(0), pozostaleOdpoczynki(MAX_ODPOCZYNKOW) {
    if (nazwa.empty() || czySameSpacjeDruzyna(nazwa)) {
        throw std::invalid_argument("Nazwa druzyny nie moze byc pusta");
    }
}

std::unique_ptr<Postac> Druzyna::stworzBohatera(int numerKlasy, const std::string& imie) {
    std::unique_ptr<Postac> bohater;
    switch (numerKlasy) {
        case 1: bohater = std::make_unique<Wojownik>(); break;
        case 2: bohater = std::make_unique<Mag>(); break;
        case 3: bohater = std::make_unique<Zlodziej>(); break;
        case 4: bohater = std::make_unique<Kaplan>(); break;
        case 5: bohater = std::make_unique<Lucznik>(); break;
        case 6: bohater = std::make_unique<Gladiator>(); break;
        case 7: bohater = std::make_unique<Bard>(); break;
        default:
            throw std::invalid_argument("Niepoprawny numer klasy bohatera (1-7)");
    }
    if (!imie.empty()) {
        bohater->setNazwa(imie);
    }
    return bohater;
}

std::string Druzyna::getNazwa() const {
    return nazwa;
}

void Druzyna::setNazwa(const std::string& nowaNazwa) {
    if (nowaNazwa.empty() || czySameSpacjeDruzyna(nowaNazwa)) {
        throw std::invalid_argument("Nazwa druzyny nie moze byc pusta");
    }
    nazwa = nowaNazwa;
}

size_t Druzyna::getLiczbaBohaterow() const {
    return bohaterowie.size();
}

size_t Druzyna::getLiczbaPrzedmiotow() const {
    return ekwipunek.size();
}

size_t Druzyna::getAktywnyIndeks() const {
    return aktywnyIndeks;
}

int Druzyna::getPozostaleOdpoczynki() const {
    return pozostaleOdpoczynki;
}

Postac& Druzyna::getAktywnyBohater() {
    if (bohaterowie.empty()) {
        throw std::runtime_error("Druzyna jest pusta");
    }
    return *bohaterowie[aktywnyIndeks];
}

const Postac& Druzyna::getAktywnyBohater() const {
    if (bohaterowie.empty()) {
        throw std::runtime_error("Druzyna jest pusta");
    }
    return *bohaterowie[aktywnyIndeks];
}

Postac& Druzyna::getBohater(size_t indeks) {
    if (indeks >= bohaterowie.size()) {
        throw std::out_of_range("Niepoprawny indeks bohatera");
    }
    return *bohaterowie[indeks];
}

const Postac& Druzyna::getBohater(size_t indeks) const {
    if (indeks >= bohaterowie.size()) {
        throw std::out_of_range("Niepoprawny indeks bohatera");
    }
    return *bohaterowie[indeks];
}

const Przedmiot& Druzyna::getPrzedmiot(size_t indeks) const {
    if (indeks >= ekwipunek.size()) {
        throw std::out_of_range("Niepoprawny indeks przedmiotu");
    }
    return ekwipunek[indeks];
}

void Druzyna::dodajBohatera(std::unique_ptr<Postac> bohater) {
    if (!bohater) {
        throw std::invalid_argument("Wskaznik bohatera nie moze byc pusty");
    }
    if (bohaterowie.size() >= MAX_ROZMIAR) {
        throw std::runtime_error("Druzyna moze liczyc maksymalnie 3 bohaterow");
    }
    bohaterowie.push_back(std::move(bohater));
}

void Druzyna::usunBohatera(size_t indeks) {
    if (indeks >= bohaterowie.size()) {
        throw std::out_of_range("Niepoprawny indeks bohatera do usuniecia");
    }
    bohaterowie.erase(bohaterowie.begin() + static_cast<std::ptrdiff_t>(indeks));
    if (bohaterowie.empty()) {
        aktywnyIndeks = 0;
    } else if (indeks < aktywnyIndeks) {
        --aktywnyIndeks;
    } else if (aktywnyIndeks >= bohaterowie.size()) {
        aktywnyIndeks = 0;
    }
}

void Druzyna::zamienBohateraWSkladzie(size_t indeks, std::unique_ptr<Postac> nowyBohater) {
    if (indeks >= bohaterowie.size()) {
        throw std::out_of_range("Niepoprawny indeks bohatera do zamiany");
    }
    if (!nowyBohater) {
        throw std::invalid_argument("Nowy bohater nie moze byc pusty");
    }
    bohaterowie[indeks] = std::move(nowyBohater);
}

Postac* Druzyna::znajdzBohatera(const std::string& imie) const {
    for (size_t i = 0; i < bohaterowie.size(); ++i) {
        if (bohaterowie[i]->getNazwa() == imie) {
            return bohaterowie[i].get();
        }
    }
    return nullptr;
}

void Druzyna::zmienNazweBohatera(size_t indeks, const std::string& nowaNazwa) {
    if (indeks >= bohaterowie.size()) {
        throw std::out_of_range("Niepoprawny indeks bohatera");
    }
    bohaterowie[indeks]->setNazwa(nowaNazwa);
}

Druzyna& Druzyna::operator+=(const Przedmiot& p) {
    if (p.getIlosc() <= 0) {
        return *this;
    }
    for (size_t i = 0; i < ekwipunek.size(); ++i) {
        if (ekwipunek[i] == p) {
            ekwipunek[i].setIlosc(ekwipunek[i].getIlosc() + p.getIlosc());
            return *this;
        }
    }
    ekwipunek.push_back(p);
    return *this;
}

void Druzyna::usunPrzedmiot(size_t indeks) {
    if (indeks >= ekwipunek.size()) {
        throw std::out_of_range("Niepoprawny indeks przedmiotu do usuniecia");
    }
    ekwipunek.erase(ekwipunek.begin() + static_cast<std::ptrdiff_t>(indeks));
}

Przedmiot* Druzyna::znajdzPrzedmiot(const std::string& nazwaPrzedmiotu) {
    if (nazwaPrzedmiotu.empty() || czySameSpacjeDruzyna(nazwaPrzedmiotu)) {
        return nullptr;
    }
    Przedmiot wzorzec(nazwaPrzedmiotu, Kategoria::MIKSTURA, 0, 0, 0);
    for (size_t i = 0; i < ekwipunek.size(); ++i) {
        if (ekwipunek[i] == wzorzec) {
            return &ekwipunek[i];
        }
    }
    return nullptr;
}

void Druzyna::ulepszPrzedmiot(size_t indeks, int bonusLeczenia, int bonusObrazen) {
    if (indeks >= ekwipunek.size()) {
        throw std::out_of_range("Niepoprawny indeks przedmiotu do ulepszenia");
    }
    if (bonusLeczenia < 0 || bonusObrazen < 0) {
        throw std::invalid_argument("Bonusy ulepszenia nie moga byc ujemne");
    }
    Przedmiot& p = ekwipunek[indeks];
    if (p.getPoziomUlepszenia() >= Przedmiot::MAX_POZIOM_ULEPSZENIA) {
        throw std::runtime_error("Przedmiot ma juz maksymalny poziom ulepszenia");
    }
    bool zmieniono = false;
    if (bonusLeczenia > 0 && p.getLeczenie() > 0) {
        p.setLeczenie(p.getLeczenie() + bonusLeczenia);
        zmieniono = true;
    }
    if (bonusObrazen > 0 && p.getObrazenia() > 0) {
        p.setObrazenia(p.getObrazenia() + bonusObrazen);
        zmieniono = true;
    }
    if (!zmieniono) {
        throw std::runtime_error("Tego przedmiotu nie da sie ulepszyc");
    }
    p.podniesPoziomUlepszenia();
}

Przedmiot Druzyna::zuzyjPrzedmiot(size_t indeks) {
    if (indeks >= ekwipunek.size()) {
        throw std::out_of_range("Niepoprawny indeks przedmiotu");
    }
    if (ekwipunek[indeks].getIlosc() <= 0) {
        throw std::runtime_error("Brak sztuk tego przedmiotu w ekwipunku");
    }
    Przedmiot uzyty = ekwipunek[indeks];
    int pozostalo = ekwipunek[indeks].getIlosc() - 1;
    if (pozostalo == 0) {
        ekwipunek.erase(ekwipunek.begin() + static_cast<std::ptrdiff_t>(indeks));
    } else {
        ekwipunek[indeks].setIlosc(pozostalo);
    }
    return uzyty;
}

void Druzyna::zmienAktywnego(size_t indeks) {
    if (indeks >= bohaterowie.size()) {
        throw std::out_of_range("Niepoprawny indeks bohatera");
    }
    if (indeks == aktywnyIndeks) {
        throw std::runtime_error("Ten bohater jest juz aktywny na arenie");
    }
    if (!bohaterowie[indeks]->czyZyje()) {
        throw std::runtime_error("Nie mozna wystawic pokonanego bohatera");
    }
    aktywnyIndeks = indeks;
}

bool Druzyna::przelaczNaKolejnegoZywego() {
    for (size_t i = 0; i < bohaterowie.size(); ++i) {
        if (bohaterowie[i]->czyZyje()) {
            aktywnyIndeks = i;
            return true;
        }
    }
    return false;
}

void Druzyna::karaZaPerswazje(int procent) {
    for (size_t i = 0; i < bohaterowie.size(); ++i) {
        if (bohaterowie[i]->czyZyje()) {
            bohaterowie[i]->utracProcentHp(procent);
        }
    }
    if (!bohaterowie.empty() && !bohaterowie[aktywnyIndeks]->czyZyje()) {
        przelaczNaKolejnegoZywego();
    }
}

void Druzyna::odpocznijWObozie() {
    if (pozostaleOdpoczynki <= 0) {
        throw std::runtime_error("Wykorzystano juz odpoczynek w tym etapie");
    }
    bool ktosRanny = false;
    for (size_t i = 0; i < bohaterowie.size(); ++i) {
        if (bohaterowie[i]->getHp() < bohaterowie[i]->getMaxHp()) {
            ktosRanny = true;
            break;
        }
    }
    if (!ktosRanny) {
        throw std::runtime_error("Cala druzyna ma juz pelne zdrowie");
    }
    for (size_t i = 0; i < bohaterowie.size(); ++i) {
        bohaterowie[i]->ulecz(bohaterowie[i]->getMaxHp());
    }
    if (!bohaterowie.empty()) {
        aktywnyIndeks = 0;
    }
    pozostaleOdpoczynki--;
}

void Druzyna::resetujOdpoczynki() {
    pozostaleOdpoczynki = MAX_ODPOCZYNKOW;
}

bool Druzyna::czyKtosZyje() const {
    for (size_t i = 0; i < bohaterowie.size(); ++i) {
        if (bohaterowie[i]->czyZyje()) {
            return true;
        }
    }
    return false;
}

int Druzyna::getSredniPoziom() const {
    if (bohaterowie.empty()) {
        return 1;
    }
    int suma = 0;
    for (size_t i = 0; i < bohaterowie.size(); ++i) {
        suma += bohaterowie[i]->getPoziom();
    }
    return suma / static_cast<int>(bohaterowie.size());
}