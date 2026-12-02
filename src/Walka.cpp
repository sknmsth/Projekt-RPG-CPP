#include "Walka.h"
#include <stdexcept>
#include <random>
#include <sstream>

static int losujRzutPerswazji(int minVal, int maxVal) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(gen);
}

Walka::Walka(Druzyna& d, Przeciwnik& p)
    : druzyna(d), przeciwnik(p), zadaneObrazenia(d.getLiczbaBohaterow(), 0),
      stan(StanWalki::W_TRAKCIE), numerTury(1), nagrodaRozdana(false) {
    if (druzyna.getLiczbaBohaterow() == 0) {
        throw std::runtime_error("Nie mozna rozpoczac walki pusta druzyna");
    }
    if (!druzyna.czyKtosZyje()) {
        throw std::runtime_error("Wszyscy bohaterowie sa pokonani");
    }
    if (!przeciwnik.czyZyje()) {
        throw std::runtime_error("Przeciwnik jest juz pokonany");
    }
    if (!druzyna.getAktywnyBohater().czyZyje()) {
        druzyna.przelaczNaKolejnegoZywego();
    }
}

StanWalki Walka::getStan() const { return stan; }
bool Walka::czyZakonczona() const { return stan != StanWalki::W_TRAKCIE; }
int Walka::getNumerTury() const { return numerTury; }
const Przeciwnik& Walka::getPrzeciwnik() const { return przeciwnik; }

int Walka::getZadaneObrazenia(size_t indeksBohatera) const {
    if (indeksBohatera >= zadaneObrazenia.size()) {
        throw std::out_of_range("Niepoprawny indeks bohatera w statystykach walki");
    }
    return zadaneObrazenia[indeksBohatera];
}

std::string Walka::turaPrzeciwnika() {
    std::ostringstream log;
    Postac& cel = druzyna.getAktywnyBohater();
    int hpPrzed = cel.getHp();
    int mocAtaku = przeciwnik.atakuj();
    cel.otrzymajObrazenia(mocAtaku);
    int faktyczne = hpPrzed - cel.getHp();

    if (faktyczne == 0) {
        log << przeciwnik.getNazwa() << " atakuje, ale " << cel.getNazwa() << " wykonuje unik!";
    } else {
        log << przeciwnik.getNazwa() << " zadaje " << faktyczne << " obrazen bohaterowi " << cel.getNazwa() << ".";
    }

    if (!cel.czyZyje()) {
        log << " " << cel.getNazwa() << " pada na arenie!";
        if (!druzyna.czyKtosZyje()) {
            stan = StanWalki::PRZEGRANA;
            log << " Cala druzyna zostala pokonana.";
        } else {
            druzyna.przelaczNaKolejnegoZywego();
            log << " Do walki wkracza " << druzyna.getAktywnyBohater().getNazwa() << "!";
        }
    }
    return log.str();
}

std::string Walka::rozdzielExp() {
    if (nagrodaRozdana) {
        return "";
    }
    nagrodaRozdana = true;

    int nagroda = przeciwnik.getNagrodaExp();
    int sumaObrazen = 0;
    for (size_t i = 0; i < zadaneObrazenia.size(); ++i) {
        sumaObrazen += zadaneObrazenia[i];
    }

    std::ostringstream log;
    log << "Zdobyty EXP: ";

    if (sumaObrazen > 0) {
        bool pierwszy = true;
        for (size_t i = 0; i < druzyna.getLiczbaBohaterow(); ++i) {
            int obr = zadaneObrazenia[i];
            int procent = (obr * 100) / sumaObrazen;
            int przydzial = (nagroda * obr) / sumaObrazen;
            if (przydzial > 0) {
                Postac& bohater = druzyna.getBohater(i);
                int lvlPrzed = bohater.getPoziom();
                bohater.dodajExp(przydzial);
                if (!pierwszy) {
                    log << ", ";
                }
                log << bohater.getNazwa() << " +" << przydzial << " (" << procent << "% obr.)";
                if (bohater.getPoziom() > lvlPrzed) {
                    log << " [LVL " << bohater.getPoziom() << "!]";
                }
                pierwszy = false;
            }
        }
    } else {
        size_t zywi = 0;
        for (size_t i = 0; i < druzyna.getLiczbaBohaterow(); ++i) {
            if (druzyna.getBohater(i).czyZyje()) {
                zywi++;
            }
        }
        if (zywi > 0) {
            int baza = nagroda / static_cast<int>(zywi);
            int reszta = nagroda % static_cast<int>(zywi);
            bool pierwszy = true;
            for (size_t i = 0; i < druzyna.getLiczbaBohaterow(); ++i) {
                Postac& bohater = druzyna.getBohater(i);
                if (bohater.czyZyje()) {
                    int przydzial = baza + ((i == druzyna.getAktywnyIndeks()) ? reszta : 0);
                    int lvlPrzed = bohater.getPoziom();
                    bohater.dodajExp(przydzial);
                    if (!pierwszy) {
                        log << ", ";
                    }
                    log << bohater.getNazwa() << " +" << przydzial;
                    if (bohater.getPoziom() > lvlPrzed) {
                        log << " [LVL " << bohater.getPoziom() << "!]";
                    }
                    pierwszy = false;
                }
            }
        }
    }
    return log.str();
}

std::string Walka::akcjaAtak(size_t indeksUmiejetnosci) {
    if (czyZakonczona()) {
        throw std::runtime_error("Walka juz sie zakonczyla");
    }

    std::ostringstream log;
    size_t idx = druzyna.getAktywnyIndeks();
    Postac& aktywny = druzyna.getAktywnyBohater();

    WynikAtaku wynik = aktywny.uzyjUmiejetnosci(indeksUmiejetnosci);
    int hpPrzed = przeciwnik.getHp();
    przeciwnik.otrzymajObrazenia(wynik.obrazenia);
    int faktyczne = hpPrzed - przeciwnik.getHp();
    zadaneObrazenia[idx] += faktyczne;

    log << aktywny.getNazwa() << " uzywa " << wynik.nazwaAtaku << " i zadaje " << faktyczne << " obr.";

    if (wynik.leczenie > 0) {
        int hpBohPrzed = aktywny.getHp();
        aktywny.ulecz(wynik.leczenie);
        int uleczono = aktywny.getHp() - hpBohPrzed;
        if (uleczono > 0) {
            log << " (+ " << uleczono << " HP)";
        }
    }
    log << "!";
    numerTury++;

    if (!przeciwnik.czyZyje()) {
        stan = StanWalki::WYGRANA_WALKA;
        log << " " << przeciwnik.getNazwa() << " pokonany! " << rozdzielExp();
        return log.str();
    }

    log << " " << turaPrzeciwnika();
    return log.str();
}

std::string Walka::akcjaUzyjPrzedmiotu(size_t indeksPrzedmiotu) {
    if (czyZakonczona()) {
        throw std::runtime_error("Walka juz sie zakonczyla");
    }

    size_t idx = druzyna.getAktywnyIndeks();
    Postac& aktywny = druzyna.getAktywnyBohater();
    const Przedmiot& podglad = druzyna.getPrzedmiot(indeksPrzedmiotu);
    if (podglad.getLeczenie() > 0 && podglad.getObrazenia() == 0 && aktywny.getHp() >= aktywny.getMaxHp()) {
        throw std::runtime_error(aktywny.getNazwa() + " ma juz pelne zdrowie");
    }

    std::ostringstream log;
    Przedmiot uzyty = druzyna.zuzyjPrzedmiot(indeksPrzedmiotu);

    log << aktywny.getNazwa() << " uzywa " << uzyty.getNazwa() << ".";

    if (uzyty.getLeczenie() > 0) {
        int hpPrzed = aktywny.getHp();
        aktywny.ulecz(uzyty.getLeczenie());
        int uleczono = aktywny.getHp() - hpPrzed;
        log << " Odzyskuje " << uleczono << " HP.";
    }

    if (uzyty.getObrazenia() > 0) {
        int hpPrzed = przeciwnik.getHp();
        przeciwnik.otrzymajObrazenia(uzyty.getObrazenia());
        int faktyczne = hpPrzed - przeciwnik.getHp();
        zadaneObrazenia[idx] += faktyczne;
        log << " Zadaje " << faktyczne << " obrazen wrogowi.";
    }

    numerTury++;

    if (!przeciwnik.czyZyje()) {
        stan = StanWalki::WYGRANA_WALKA;
        log << " " << przeciwnik.getNazwa() << " pokonany! " << rozdzielExp();
        return log.str();
    }

    log << " " << turaPrzeciwnika();
    return log.str();
}

std::string Walka::akcjaZmianaBohatera(size_t indeksBohatera) {
    if (czyZakonczona()) {
        throw std::runtime_error("Walka juz sie zakonczyla");
    }

    druzyna.zmienAktywnego(indeksBohatera);
    numerTury++;

    std::ostringstream log;
    log << "Zmiana! Na arene wchodzi " << druzyna.getAktywnyBohater().getNazwa() << ". "
        << turaPrzeciwnika();
    return log.str();
}

std::string Walka::akcjaPrzegadaj() {
    if (czyZakonczona()) {
        throw std::runtime_error("Walka juz sie zakonczyla");
    }

    Postac& aktywny = druzyna.getAktywnyBohater();
    int rzut = losujRzutPerswazji(0, 15);
    int moc = aktywny.mocPerswazji() + rzut;
    numerTury++;

    std::ostringstream log;
    if (moc >= przeciwnik.getUpor()) {
        stan = StanWalki::WYGRANA_PERSWAZJA;
        log << aktywny.getNazwa() << " przekonuje " << przeciwnik.getNazwa()
            << " do pokojowego poddania sie! " << rozdzielExp();
        return log.str();
    }

    druzyna.karaZaPerswazje(10);
    log << "Perswazja nieudana! Cala druzyna traci 10% aktualnego HP.";
    if (!druzyna.czyKtosZyje()) {
        stan = StanWalki::PRZEGRANA;
        log << " Cala druzyna padla z wyczerpania.";
    }
    return log.str();
}