#include "Timer.h"
#include <sstream>
#include <iomanip>

Timer::Timer()
    : czasStartu(std::chrono::steady_clock::now()), zakumulowaneSekundy(0.0), aktywny(false) {}

void Timer::start() {
    zakumulowaneSekundy = 0.0;
    czasStartu = std::chrono::steady_clock::now();
    aktywny = true;
}

void Timer::pauza() {
    if (!aktywny) {
        return;
    }
    auto teraz = std::chrono::steady_clock::now();
    std::chrono::duration<double> roznica = teraz - czasStartu;
    zakumulowaneSekundy += roznica.count();
    aktywny = false;
}

void Timer::wznow() {
    if (aktywny) {
        return;
    }
    czasStartu = std::chrono::steady_clock::now();
    aktywny = true;
}

void Timer::reset() {
    zakumulowaneSekundy = 0.0;
    aktywny = false;
}

bool Timer::czyAktywny() const {
    return aktywny;
}

double Timer::getCzasSekundy() const {
    if (!aktywny) {
        return zakumulowaneSekundy;
    }
    auto teraz = std::chrono::steady_clock::now();
    std::chrono::duration<double> roznica = teraz - czasStartu;
    return zakumulowaneSekundy + roznica.count();
}

std::string Timer::getSformatowanyCzas() const {
    int calkowiteSetne = static_cast<int>(getCzasSekundy() * 100.0);
    int minuty = calkowiteSetne / 6000;
    int sekundy = (calkowiteSetne / 100) % 60;
    int setne = calkowiteSetne % 100;

    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(2) << minuty << ":"
        << std::setw(2) << sekundy << "."
        << std::setw(2) << setne;
    return oss.str();
}