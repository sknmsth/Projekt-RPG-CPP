#pragma once
#include "Postac.h"

enum class TypPrzeciwnika {
    GOBLIN,
    BANDYTA,
    SZKIELET,
    UPIOR,
    ORK,
    GOLEM,
    KULTYSTA,
    DEMON,
    BOSS_KROL_GOBLINOW,
    BOSS_NEKROMANTA,
    BOSS_WODZ_ORKOW,
    BOSS_PRADAWNY_SMOK
};

class Przeciwnik : public Postac {
    private:
        TypPrzeciwnika typ;
        int silaAtaku, upor, nagrodaExp;
        bool boss;

    public:
        Przeciwnik();
        Przeciwnik(const std::string& n, const std::string& sprite, TypPrzeciwnika t,
                   int maksymalneHp, int lvl, int atak, int up, int expNagroda, bool czyBoss);

        TypPrzeciwnika getTyp() const;
        int getSilaAtaku() const;
        int getUpor() const;
        int getNagrodaExp() const;
        bool czyBoss() const;

        int atakuj() const override;
        int mocPerswazji() const override;
        void awansujStatystyki() override;
        std::string getNazwaKlasy() const override;
        void wypisz(std::ostream& os) const override;

        static Przeciwnik stworz(TypPrzeciwnika typ, int poziomDruzyny);
        static Przeciwnik generujLosowego(int poziomDruzyny, int etap = 0);
        static Przeciwnik generujBossa(int numerEtapu, int poziomDruzyny);
};