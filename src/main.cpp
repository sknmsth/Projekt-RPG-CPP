#include <iostream>
#include <exception>
#include "GraGUI.h"

int main() {
    try {
        GraGUI gra;
        gra.uruchom();
    } catch (const std::exception& e) {
        std::cerr << "Krytyczny blad: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}