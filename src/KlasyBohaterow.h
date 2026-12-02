#pragma once
#include "Postac.h"

class Wojownik : public Postac {
    private:
        int sila, pancerz;

    public:
        Wojownik();
        Wojownik(const std::string& n, int maksymalneHp, int s, int p);

        int getSila() const;
        int getPancerz() const;

        void otrzymajObrazenia(int obrazenia) override;
        int atakuj() const override;
        std::vector<Umiejetnosc> getUmiejetnosci() const override;
        WynikAtaku uzyjUmiejetnosci(size_t indeks) const override;
        int mocPerswazji() const override;
        void awansujStatystyki() override;
        std::string getNazwaKlasy() const override;
        void wypisz(std::ostream& os) const override;
};

class Mag : public Postac {
    private:
        int moc, inteligencja;

    public:
        Mag();
        Mag(const std::string& n, int maksymalneHp, int m, int intel);

        int getMoc() const;
        int getInteligencja() const;

        int atakuj() const override;
        std::vector<Umiejetnosc> getUmiejetnosci() const override;
        WynikAtaku uzyjUmiejetnosci(size_t indeks) const override;
        int mocPerswazji() const override;
        void awansujStatystyki() override;
        std::string getNazwaKlasy() const override;
        void wypisz(std::ostream& os) const override;
};

class Zlodziej : public Postac {
    private:
        int zrecznosc, szczescie;

    public:
        Zlodziej();
        Zlodziej(const std::string& n, int maksymalneHp, int zrecz, int szcz);

        int getZrecznosc() const;
        int getSzczescie() const;

        void otrzymajObrazenia(int obrazenia) override;
        int atakuj() const override;
        std::vector<Umiejetnosc> getUmiejetnosci() const override;
        WynikAtaku uzyjUmiejetnosci(size_t indeks) const override;
        int mocPerswazji() const override;
        void awansujStatystyki() override;
        std::string getNazwaKlasy() const override;
        void wypisz(std::ostream& os) const override;
};

class Kaplan : public Postac {
    private:
        int wiara, inteligencja;

    public:
        Kaplan();
        Kaplan(const std::string& n, int maksymalneHp, int w, int intel);

        int getWiara() const;
        int getInteligencja() const;

        int atakuj() const override;
        std::vector<Umiejetnosc> getUmiejetnosci() const override;
        WynikAtaku uzyjUmiejetnosci(size_t indeks) const override;
        int mocPerswazji() const override;
        void awansujStatystyki() override;
        std::string getNazwaKlasy() const override;
        void wypisz(std::ostream& os) const override;
};

class Lucznik : public Postac {
    private:
        int sprawnosc, zrecznosc;

    public:
        Lucznik();
        Lucznik(const std::string& n, int maksymalneHp, int spr, int zrecz);

        int getSprawnosc() const;
        int getZrecznosc() const;

        int atakuj() const override;
        std::vector<Umiejetnosc> getUmiejetnosci() const override;
        WynikAtaku uzyjUmiejetnosci(size_t indeks) const override;
        int mocPerswazji() const override;
        void awansujStatystyki() override;
        std::string getNazwaKlasy() const override;
        void wypisz(std::ostream& os) const override;
};

class Gladiator : public Postac {
    private:
        int sila, furia;

    public:
        Gladiator();
        Gladiator(const std::string& n, int maksymalneHp, int s, int f);

        int getSila() const;
        int getFuria() const;

        int atakuj() const override;
        std::vector<Umiejetnosc> getUmiejetnosci() const override;
        WynikAtaku uzyjUmiejetnosci(size_t indeks) const override;
        int mocPerswazji() const override;
        void awansujStatystyki() override;
        std::string getNazwaKlasy() const override;
        void wypisz(std::ostream& os) const override;
};

class Bard : public Postac {
    private:
        int charyzma, zrecznosc;

    public:
        Bard();
        Bard(const std::string& n, int maksymalneHp, int charz, int zrecz);

        int getCharyzma() const;
        int getZrecznosc() const;

        void otrzymajObrazenia(int obrazenia) override;
        int atakuj() const override;
        std::vector<Umiejetnosc> getUmiejetnosci() const override;
        WynikAtaku uzyjUmiejetnosci(size_t indeks) const override;
        int mocPerswazji() const override;
        void awansujStatystyki() override;
        std::string getNazwaKlasy() const override;
        void wypisz(std::ostream& os) const override;
};