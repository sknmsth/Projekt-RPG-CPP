#include "Przeciwnik.h"
#include <stdexcept>
#include <random>
#include <vector>

static int losujIndeks(int minVal, int maxVal) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(gen);
}

Przeciwnik::Przeciwnik()
    : Postac("Goblin", "goblin", 60, 1), typ(TypPrzeciwnika::GOBLIN),
      silaAtaku(12), upor(25), nagrodaExp(50), boss(false) {}

Przeciwnik::Przeciwnik(const std::string& n, const std::string& sprite, TypPrzeciwnika t,
                       int maksymalneHp, int lvl, int atak, int up, int expNagroda, bool czyBoss)
    : Postac(n, sprite, maksymalneHp, lvl), typ(t),
      silaAtaku(atak), upor(up), nagrodaExp(expNagroda), boss(czyBoss) {
    if (silaAtaku < 0 || upor < 0 || nagrodaExp < 0) {
        throw std::invalid_argument("Statystyki przeciwnika nie moga byc ujemne");
    }
}

TypPrzeciwnika Przeciwnik::getTyp() const { return typ; }
int Przeciwnik::getSilaAtaku() const { return silaAtaku; }
int Przeciwnik::getUpor() const { return upor; }
int Przeciwnik::getNagrodaExp() const { return nagrodaExp; }
bool Przeciwnik::czyBoss() const { return boss; }

int Przeciwnik::atakuj() const {
    return silaAtaku;
}

int Przeciwnik::mocPerswazji() const {
    return upor;
}

void Przeciwnik::awansujStatystyki() {
    silaAtaku += 3;
    upor += 5;
}

std::string Przeciwnik::getNazwaKlasy() const {
    return boss ? "Boss" : "Przeciwnik";
}

void Przeciwnik::wypisz(std::ostream& os) const {
    os << nazwa << " [" << getNazwaKlasy() << " | LVL " << poziom << "] HP: " << hp << "/" << maxHp
       << " | Atak: " << silaAtaku << " | Upor: " << upor << " | EXP: " << nagrodaExp;
}

Przeciwnik Przeciwnik::stworz(TypPrzeciwnika typ, int poziomDruzyny) {
    int lvl = (poziomDruzyny < 1) ? 1 : poziomDruzyny;
    int skala = lvl - 1;

    switch (typ) {
        case TypPrzeciwnika::GOBLIN:
            return Przeciwnik("Goblin", "goblin", typ, 65 + skala * 15, lvl, 12 + skala * 3, 25 + skala * 4, 55 + skala * 20, false);
        case TypPrzeciwnika::BANDYTA:
            return Przeciwnik("Bandyta", "bandyta", typ, 80 + skala * 18, lvl, 16 + skala * 4, 35 + skala * 5, 70 + skala * 22, false);
        case TypPrzeciwnika::SZKIELET:
            return Przeciwnik("Szkielet", "szkielet", typ, 75 + skala * 16, lvl, 19 + skala * 4, 55 + skala * 6, 80 + skala * 25, false);
        case TypPrzeciwnika::UPIOR:
            return Przeciwnik("Upior", "upior", typ, 90 + skala * 20, lvl, 21 + skala * 5, 45 + skala * 6, 95 + skala * 28, false);
        case TypPrzeciwnika::ORK:
            return Przeciwnik("Ork", "ork", typ, 120 + skala * 25, lvl, 24 + skala * 5, 60 + skala * 7, 115 + skala * 30, false);
        case TypPrzeciwnika::GOLEM:
            return Przeciwnik("Golem", "golem", typ, 150 + skala * 30, lvl, 22 + skala * 5, 75 + skala * 8, 130 + skala * 35, false);
        case TypPrzeciwnika::KULTYSTA:
            return Przeciwnik("Kultysta", "kultysta", typ, 105 + skala * 22, lvl, 28 + skala * 6, 50 + skala * 7, 140 + skala * 38, false);
        case TypPrzeciwnika::DEMON:
            return Przeciwnik("Demon", "demon", typ, 140 + skala * 28, lvl, 32 + skala * 7, 80 + skala * 9, 165 + skala * 42, false);
        case TypPrzeciwnika::BOSS_KROL_GOBLINOW:
            return Przeciwnik("LOSKA", "boss_krol_goblinow", typ, 190 + skala * 35, lvl + 1, 24 + skala * 5, 65 + skala * 8, 220 + skala * 50, true);
        case TypPrzeciwnika::BOSS_NEKROMANTA:
            return Przeciwnik("Ojciec Krzychu", "boss_nekromanta", typ, 230 + skala * 40, lvl + 1, 30 + skala * 6, 80 + skala * 9, 280 + skala * 60, true);
        case TypPrzeciwnika::BOSS_PRADAWNY_SMOK:
            return Przeciwnik("Jakub Pieniadz", "boss_pradawny_smok", typ, 290 + skala * 45, lvl + 1, 36 + skala * 7, 90 + skala * 10, 350 + skala * 70, true);
        case TypPrzeciwnika::BOSS_WODZ_ORKOW:
            return Przeciwnik("Slavemente Wesolkov", "boss_wodz_orkow", typ, 380 + skala * 55, lvl + 2, 44 + skala * 8, 110 + skala * 12, 500 + skala * 90, true);
    }
    throw std::invalid_argument("Nieznany typ przeciwnika");
}

Przeciwnik Przeciwnik::generujLosowego(int poziomDruzyny, int etap) {
    std::vector<TypPrzeciwnika> pula;
    if (etap == 1) {
        pula = {TypPrzeciwnika::GOBLIN, TypPrzeciwnika::BANDYTA};
    } else if (etap == 2) {
        pula = {TypPrzeciwnika::SZKIELET, TypPrzeciwnika::UPIOR};
    } else if (etap == 3) {
        pula = {TypPrzeciwnika::ORK, TypPrzeciwnika::GOLEM};
    } else if (etap == 4) {
        pula = {TypPrzeciwnika::KULTYSTA, TypPrzeciwnika::DEMON};
    } else {
        pula = {
            TypPrzeciwnika::GOBLIN, TypPrzeciwnika::BANDYTA,
            TypPrzeciwnika::SZKIELET, TypPrzeciwnika::UPIOR,
            TypPrzeciwnika::ORK, TypPrzeciwnika::GOLEM,
            TypPrzeciwnika::KULTYSTA, TypPrzeciwnika::DEMON
        };
    }
    int idx = losujIndeks(0, static_cast<int>(pula.size()) - 1);
    return stworz(pula[idx], poziomDruzyny);
}

Przeciwnik Przeciwnik::generujBossa(int numerEtapu, int poziomDruzyny) {
    switch (numerEtapu) {
        case 1: return stworz(TypPrzeciwnika::BOSS_KROL_GOBLINOW, poziomDruzyny);
        case 2: return stworz(TypPrzeciwnika::BOSS_NEKROMANTA, poziomDruzyny);
        case 3: return stworz(TypPrzeciwnika::BOSS_PRADAWNY_SMOK, poziomDruzyny);
        case 4: return stworz(TypPrzeciwnika::BOSS_WODZ_ORKOW, poziomDruzyny);
        default:
            throw std::invalid_argument("Numer etapu bossa musi byc z zakresu 1-4");
    }
}