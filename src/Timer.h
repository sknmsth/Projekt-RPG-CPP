#pragma once
#include <chrono>
#include <string>

class Timer {
    private:
        std::chrono::steady_clock::time_point czasStartu;
        double zakumulowaneSekundy;
        bool aktywny;

    public:
        Timer();

        void start();
        void pauza();
        void wznow();
        void reset();

        bool czyAktywny() const;
        double getCzasSekundy() const;
        std::string getSformatowanyCzas() const;
};