#pragma once
#include <random>

// Jeden wspolny generator liczb losowych dla calego programu.
// (static wewnatrz funkcji inline = dokladnie jedna instancja we wszystkich plikach .cpp)
inline int losujLiczbe(int minVal, int maxVal) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(gen);
}
